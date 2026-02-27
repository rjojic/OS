#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <ftw.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define UNUSED(x) ((void) x)

int findFifoFiles(const char *filepath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    UNUSED(typeflag);
    UNUSED(ftwbuf);

    if(S_ISFIFO(sb->st_mode) && (S_IRGRP & sb->st_mode)){
        printf("%s\n", filepath);
    }

    return 0;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    check_error(nftw(argv[1], findFifoFiles, 50, FTW_PHYS) != -1, "nftw");

    return 0;
}