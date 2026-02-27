#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>

#define MAX_SIZE 256

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)


int main(int argc, char **argv){
    check_error(argc >= 2, "usage: ./a.out fp1 fp2 ... fpN");

    size_t size = 0;
    bool goodFile = false;
    char *name;

    struct passwd *pw;
    struct stat fileinfo;

    for(int i = 1; i < argc; i++){
        if(stat(argv[i], &fileinfo) == -1){
            continue;
        }
        if(!goodFile){
            goodFile = true;
            size = fileinfo.st_size;
            pw = getpwuid(fileinfo.st_uid);
            name = argv[i];
        }else if(size < fileinfo.st_size){
            size = fileinfo.st_size;
            pw = getpwuid(fileinfo.st_uid);
            name = argv[i];
        }
    }

    if(goodFile){
        printf("%s %ld %s\n", pw->pw_name, size, name);
    }else{
        printf("neuspeh\n");
    }

    return 0;

}