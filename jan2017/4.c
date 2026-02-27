#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/types.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

int main(int argc, char **argv){
    check_error(argc == 4, "usage: ./a.out filepath a b");

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    struct flock lock;
    lock.l_start = a;
    lock.l_len = b;
    lock.l_whence = SEEK_SET;
    lock.l_type = F_RDLCK;

    check_error(fcntl(fd, F_GETLK, &lock) != -1, "fcntl");

    switch (lock.l_type)
    {
    case F_UNLCK:
        printf("unlocked\n");
        break;

    case F_WRLCK:
        printf("shared lock\n");
        break;

    case F_EXLCK:
        printf("exclusive lock\n");
        break;
    
    default:
        break;
    }


    return 0;
}