#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 128

int main(int argc, char **argv){
    check_error(argc == 4, "usage: ./a.out filepath a b");
    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    check_error(lseek(fd, a, SEEK_SET) != -1, "lseek");
    
    char *buffer = malloc(b+1);
    check_error(buffer != NULL, "malloc");

    check_error(read(fd, buffer, b) != -1, "read");
    buffer[b] = '\0';

    check_error(mkdir(buffer, 0777) != -1, "mkdir");
    check_error(chmod(buffer, 0777) != -1, "chmod");

    return 0;
}