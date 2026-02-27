#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>


#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 8192

int main(int argc, char **argv){
    check_error(argc == 4, "usage: ./a.out filepath a b");

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);
    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");

    int readbytes;
    int wrotebytes;
    readbytes = read(fd, buffer, MAX_SIZE);

    close(fd);
    fd = open(argv[1], O_WRONLY | O_TRUNC);
    check_error(fd != -1, "open");

    for(int i = 0; i < readbytes; i++){
        if(i >= a && i <= b){
            printf("%c", buffer[i]);
        }else{
            errno = 0;
            wrotebytes = write(fd, &buffer[i], 1);
            if(wrotebytes == -1){
                check_error(errno == 0, "write");
                break;
            }
        }
    }

    close(fd);
    printf("\n%d\n", b-a+1);

    return 0;

}