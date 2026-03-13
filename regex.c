#include <ctype.h>

int char_match(char a, char b) {
    return tolower((unsigned char)a) == tolower((unsigned char)b); /*make all case insensitive*/
}

int match_pattern(const char *text, const char *pattern) {
    if (*pattern == '\0') return *text == '\0';

    if (*(pattern + 1) == '+') { /*if + detected*/
        char target = *pattern; /*check for the same ones as well*/
        if (*text == '\0' || !char_match(*text, target)) return 0;/*if finished the name or char doesnt match*/
        
        while (*text != '\0' && char_match(*text, target)) {
            if (match_pattern(text + 1, pattern + 2)) return 1; /*if it matches*/
            text++; /*move next*/
        }
        return 0;
    }

    if (*text != '\0' && char_match(*text, *pattern)) { /*if no problem ontinue to check recursively*/
        return match_pattern(text + 1, pattern + 1);
    }
    return 0;
}