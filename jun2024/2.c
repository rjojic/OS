#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ftw.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 256
#define SECS_IN_DAY (60*60*24)
#define UNUSED(x) ((void) x)

char *extension;
size_t size = 0;

int calculateSize(const char *filepath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    UNUSED(typeflag);
    UNUSED(ftwbuf);

    time_t now = time(NULL);
    if(S_ISREG(sb->st_mode)){
        if(strstr(filepath, extension) != NULL && ((now - sb->st_mtime)/SECS_IN_DAY) < 7){
            size += sb->st_size;
        }
    }

    return 0;
}


int main(int argc, char **argv){
    check_error(argc == 3, "usage: ./a.out filepath extension");

    extension = argv[2];
    
    check_error(nftw(argv[1], calculateSize, 0, 0) != -1, "nftw");

    printf("%ld\n", size);
    return 0;
}
