#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>


#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 256

int main(int argc, char **argv){
    check_error(argc ==2, "usage: ./a.out filepath");

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");
    FILE *fin = fdopen(fd, "r");
    check_error(fin != NULL, "fdopen");

    char buffer[MAX_SIZE];
    struct flock lock;

    while(fscanf(fin, "%s", buffer) != EOF){
        lock.l_start = ftell(fin);
        lock.l_len = -strlen(buffer);
        lock.l_whence = SEEK_SET;

        check_error(fcntl(fd, F_GETLK, &lock) != -1, "fcntl");

        if(lock.l_type == F_RDLCK){
            printf("%s r\n", buffer);
        }else if(lock.l_type == F_WRLCK){
            printf("%s w\n", buffer);
        }
    }

    return 0;
}