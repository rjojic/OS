#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
    }\
}while(0)

#define MAX_SIZE 8192


int main(int argc, char **argv){
    check_error(argc == 4, "usage: ./a.out filepath a b");
    int a = atoi(argv[2]);
    int b = atoi(argv[3]);
    check_error(a < b, "a must be lower than b");

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");

    int readbytes = read(fd, buffer, MAX_SIZE);
    check_error(readbytes != -1, "readbytes");

    close(fd);
    fd = open(argv[1], O_WRONLY | O_TRUNC);
    check_error(fd != -1, "open");

    for(int i = 0; i < readbytes; i++){
        if(i >= a && i <= b){
            printf("%c", buffer[i]);
        }else{
            check_error(write(fd, &buffer[i], 1) != -1, "write");
        }
    }
    printf("\n%d\n", b-a+1);
    close(fd);
    return 0;
}