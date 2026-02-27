#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    char *path = getenv("PATH");

    char *pathfiltered = malloc(strlen(path) + 1);
    pathfiltered[0] = '\0';

    char *next = strtok(path, ":");

    do{
        struct stat fileinfo;
        check_error(stat(next, &fileinfo) != -1, "stat");

        if(fileinfo.st_mode & S_IRUSR & S_IRGRP & S_IROTH){
            printf("%s\n", next);
        }

    }while((next = strtok(NULL, ":")) != NULL);

    return 0;
}