#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ftw.h>
#include <time.h>
#include <string.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
    }\
}while(0)

#define MAX_SIZE 256
#define UNUSED(x) ((void) x)

char *lastLink = NULL;
bool linkFound = false;
time_t last_m;

int findLink(const char *filepath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    UNUSED(typeflag);
    UNUSED(ftwbuf);

    if(S_ISLNK(sb->st_mode)){
        if(!linkFound){
            lastLink = strrchr(filepath, '/');
            last_m = sb->st_mtime;
            linkFound = true;
        }else{
            if (sb->st_mtime > last_m){
                lastLink = strrchr(filepath, '/');
                last_m = sb->st_mtime;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");


    check_error(nftw(argv[1], findLink, 0, 0) != -1, "nftw");

    if(linkFound){
        printf("%s\n", lastLink);
    }else{
        printf("neuspeh\n");
    }

    return 0;
}
