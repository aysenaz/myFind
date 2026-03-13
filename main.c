#define _POSIX_C_SOURCE 200809L /*getopt gave out warnings without this*/
#include <stdio.h> 
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include "file_criterias.h"

void search(char *path, struct file_criterias criterias, int *found_count);

void handle_sigint(int sig) {
    fprintf(stderr, "\nCaught signal %d (CTRL-C). Cleaning up and exiting...\n", sig);
    exit(EXIT_SUCCESS); 
}

void print_usage(char* prog_name) {
    fprintf(stderr, "Usage: %s -w <path> [-f <pattern>] [-b <size>] [-t <type>] [-p <perms>] [-l <links>]\n", prog_name);
}

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_sigint);/*signal to handle ctrl+c*/
    struct file_criterias criterias = {NULL, NULL, -1, 'z', NULL, -1, 0}; /*set driterias to base*/
    int found_count = 0;
    int opt;

    while ((opt = getopt(argc, argv, "w:f:b:t:p:l:")) != -1) { /*criteria query*/
        criterias.criteria_set = 1;
        switch (opt) {
            case 'w': criterias.root_name = optarg; break;
            case 'f': criterias.file_name = optarg; break;
            case 'b': criterias.file_size = strtol(optarg, NULL, 10); break;
            case 't': criterias.type = optarg[0]; break;
            case 'p': criterias.permissions = optarg; break;
            case 'l': criterias.number_links = atoi(optarg); break;
            default: print_usage(argv[0]); return EXIT_FAILURE;
        }
    }
    if(criterias.root_name !=NULL && criterias.file_name == NULL && criterias.file_size == -1 && criterias.type == 'z' && criterias.permissions == NULL && criterias.number_links == -1){
        fprintf(stderr, "Error: at least one search criterion must be specified.\n"); /*is there sufficient criterias*/
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (criterias.root_name == NULL) {  /*if empty target directory*/
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    search(criterias.root_name,  criterias, &found_count);

    return EXIT_SUCCESS;
}