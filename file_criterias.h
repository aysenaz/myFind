#ifndef FILE_CRITERIAS_H
#define FILE_CRITERIAS_H

#include <sys/types.h>

struct file_criterias {
    char* root_name;
    char* file_name;
    long file_size;
    char type;         /*d, s, b, c, f, p, l*/
    char* permissions;
    int number_links;
    int criteria_set;  /*to check if at least one criteria is used*/ 
};

#endif