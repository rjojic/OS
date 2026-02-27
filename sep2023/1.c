#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <ftw.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define UNUSED(x) ((void) x)
#define MAX_SIZE 256

char *gitName = ".git";

bool isPostfix(const char *str, const char *post){
    char *tmp = strrchr(str, post[0]);
    if(tmp == NULL){
        return false;
    }

    return (strcmp(tmp, post) == 0);
}

char *findPrefix(const char *arg, char *post){
    char *retval = malloc(MAX_SIZE);
    check_error(retval != NULL, "malloc");
    if(retval == NULL){
        return NULL;
    }
    
    strcpy(retval, arg);
    if(!isPostfix(arg, post)){
        return retval;
    }

    strrchr(retval, post[0])[0] = '\0';

    return retval;

}


int printGitDirectories(const char *filepath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    UNUSED(typeflag);
    UNUSED(ftwbuf);

    if(isPostfix(filepath, gitName)){
        char *prefix = findPrefix(filepath, gitName);
        printf("%s\n", prefix);
        free(prefix);
    }
    return 0;    
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    struct stat fileinfo;
    check_error(stat(argv[1], &fileinfo) != -1, "stat");
    if(S_ISDIR(fileinfo.st_mode)){ 
        check_error(nftw(argv[1], printGitDirectories, 50, FTW_PHYS) != -1, "nftw");
    }else{
        printf("Argument is not a dir\n");
    }

    return 0;
}