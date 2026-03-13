#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "file_criterias.h"
#define MAX_FOUND 4096


int match_pattern(const char *text, const char *pattern);


typedef struct { /*struct to follow pahs to print*/
    char *paths[MAX_FOUND];
    int count;
} found_list_t;

char get_type_char(mode_t mode) {
    if (S_ISDIR(mode)) return 'd';
    if (S_ISCHR(mode)) return 'c';
    if (S_ISBLK(mode)) return 'b';
    if (S_ISREG(mode)) return 'f';
    if (S_ISFIFO(mode)) return 'p';
    if (S_ISLNK(mode)) return 'l';
    if (S_ISSOCK(mode)) return 's';
    return '?';
}

void get_perms(mode_t mode, char *str) {
    str[0] = (mode & S_IRUSR) ? 'r' : '-';
    str[1] = (mode & S_IWUSR) ? 'w' : '-';
    str[2] = (mode & S_IXUSR) ? 'x' : '-';
    str[3] = (mode & S_IRGRP) ? 'r' : '-';
    str[4] = (mode & S_IWGRP) ? 'w' : '-';
    str[5] = (mode & S_IXGRP) ? 'x' : '-';
    str[6] = (mode & S_IROTH) ? 'r' : '-';
    str[7] = (mode & S_IWOTH) ? 'w' : '-';
    str[8] = (mode & S_IXOTH) ? 'x' : '-';
    str[9] = '\0';
}
 
int is_ancestor_of_any_found(const char *full_path, const found_list_t *found) {
    size_t len = strlen(full_path); /*checks if there art any common files*/
    for (int i = 0; i < found->count; i++) {
        if (strncmp(found->paths[i], full_path, len) == 0 &&
            (found->paths[i][len] == '/' || found->paths[i][len] == '\0')) {
            return 1;
        }
    }
    return 0;
}

void found_list_free(found_list_t *found) {
    for (int i = 0; i < found->count; i++) { /*frees all paths*/
        free(found->paths[i]);
        found->paths[i] = NULL;
    }
    found->count = 0;
}

void collect_matches(const char *path, struct file_criterias criterias, found_list_t *found) {
    DIR *dir = opendir(path);
    if (!dir) { /*if directory doesnt exist just returns*/
        found->count = -1;
        return;
    }

    struct dirent *entry;
    struct stat st;
    char full_path[2048];

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        if (lstat(full_path, &st) == -1) continue;

        int match = 1;
        if (criterias.file_name && !match_pattern(entry->d_name, criterias.file_name)) match = 0;
        if (match && criterias.file_size != -1 && st.st_size != criterias.file_size) match = 0;
        if (match && criterias.type != 'z' && get_type_char(st.st_mode) != criterias.type) match = 0;
        if (match && criterias.number_links != -1 && (int)st.st_nlink != criterias.number_links) match = 0;
        if (match && criterias.permissions) {
            char p[10];
            get_perms(st.st_mode, p);
            if (strcmp(p, criterias.permissions) != 0) match = 0;
        }

        if (match && found->count < MAX_FOUND) {
            found->paths[found->count++] = strdup(full_path); /*duplicates path to save it*/
        }

        if (S_ISDIR(st.st_mode)) {
            collect_matches(full_path, criterias, found); /*calls recursvely to search deeper levels*/
        }
    }
    closedir(dir);
}

void print_tree(const char *path, int depth, const found_list_t *found) {
    DIR *dir = opendir(path);
    if (!dir) {
        return;
    }

    struct dirent *entry;
    struct stat st;
    char full_path[2048];

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);/*print target directory name*/
        if (lstat(full_path, &st) == -1) continue;

        if (!is_ancestor_of_any_found(full_path, found)) continue; /*dont print the rest if there are deeper ones with the same ancestors*/

        printf("|");
        for (int i = 0; i < (depth + 1); i++) printf("--");

        int is_match = 0;
        for (int i = 0; i < found->count; i++) {
            if (strcmp(found->paths[i], full_path) == 0) { is_match = 1; break; } /*if path matched it is match*/
        }

        if (is_match) {
            printf("\033[1;33m%s\033[0m\n", entry->d_name);
        } else {
            printf("%s\n", entry->d_name);
        }

        if (S_ISDIR(st.st_mode)) {
            print_tree(full_path, depth + 1, found); /*look up deeper recursivly*/
        }
    }
    closedir(dir);
}

void search(const char *path, struct file_criterias criterias, int *found_count) {
    found_list_t found = { .count = 0 };

    collect_matches(path, criterias, &found);
    *found_count = found.count;

    if (found.count == 0) {
        printf("\nNo matching files were found.\n");
        found_list_free(&found);
        return;
    }
    else if(found.count == -1) {
        fprintf(stderr, "Error: Cant open target directory %s\n", path);
        return;
    }

    printf("\n%s\n", path);
    print_tree(path, 0, &found);

    found_list_free(&found);
}