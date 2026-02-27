#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ftw.h>
#include <string.h>
#include <stdbool.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 256
#define UNUSED(x) ((void) x)

char *gitname = "/.git";

bool isPostfix(const char *arg, const char *post){
    char *tmp = strrchr(arg, post[0]);
    if(tmp == NULL){
        return false;
    }

    return (strcmp(tmp, post) == 0);
}

char *removePostfix(const char *arg, const char *post){
    char *retval = malloc(MAX_SIZE);
    check_error(retval != NULL, "malloc");

    strcpy(retval, arg);

    if(isPostfix(retval, post)){
        strrchr(retval, post[0])[0] = '\0';
    }

    return retval;
}

int printDirs(const char *filepath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    UNUSED(typeflag);
    UNUSED(ftwbuf);

    if(S_ISDIR(sb->st_mode) && isPostfix(filepath, gitname)){
        char *tmp = removePostfix(filepath, gitname);
        printf("%s\n", tmp);
        free(tmp);
    }

    return 0;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    check_error(nftw(argv[1], printDirs, 50, FTW_PHYS) != -1, "nftw");

    return 0;
}