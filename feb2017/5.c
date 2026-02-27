#include <stdio.h>
#include <stdlib.h>
#include <sys/file.h>
#include <string.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE:%d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)
#define MAX_SIZE 256

int main(int argc, char **argv){
    check_error(argc == 3, "usage: ./a.out filepath word");

    FILE *f = fopen(argv[1], "r");
    check_error(f != NULL, "fopen");

    char buffer[MAX_SIZE];
    struct flock lock;
    
    while(fscanf(f, "%s", buffer) != EOF){
        if(strcmp(buffer, argv[2])){
            continue;
        }
        lock.l_start = ftell(f);
        lock.l_len = -strlen(argv[2]);
        lock.l_type = F_RDLCK;
        lock.l_type = SEEK_SET;

        check_error(fcntl(f, F_GETLK, &lock) != -1, "fcntl");

        if(lock.l_type == F_RDLCK){
            printf("%d r\n", ftell(f) - strlen(argv[2]));
        }else if(lock.l_type == F_WRLCK){
            printf("%d w\n", ftell(f) - strlen(argv[2]));
        }
    }

    return 0;

}