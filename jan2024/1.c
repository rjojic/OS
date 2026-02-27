#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)


int main(int argc, char **argv){
    check_error(argc >= 2, "usage: ./a.out fp1 fp2 .... fpN");
    bool anyFound = false;
    size_t min_size;
    struct stat fileinfo;
    int retval;
    char *min_path;

    for(int i = 1; i < argc; i++){
        retval = stat(argv[i], &fileinfo);
        if(retval == -1){
            continue;
        }

        if(!anyFound){
            min_path = argv[i];
            min_size = fileinfo.st_size;
            anyFound = true;
        }else if(min_size > fileinfo.st_size){
            min_path = argv[i];
            min_size = fileinfo.st_size;
        }
    }

    if(!anyFound){
        printf("Neuspeh\n");
    }else{
        printf("%s\n", min_path);
    }

    return 0;
}