#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "LINE: %d\n", __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 256

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");
    char buffer[MAX_SIZE];

    struct flock lock;
    int fd = open(argv[1], O_RDWR);
    check_error(fd != -1, "open");

    FILE *f = fdopen(fd, "r+");
    check_error(f != NULL, "fdopen");

    while(fscanf(f, "%s", buffer) != EOF){
        if(strstr(buffer, "_test") == NULL){
            continue;
        }
        lock.l_start = ftell(f);
        lock.l_len = -strlen(buffer);
        lock.l_type = F_RDLCK;
        lock.l_whence = SEEK_SET;

        check_error(fcntl(fd, F_GETLK, &lock) != -1, "fcntl");

        if(lock.l_type == F_UNLCK){
            lock.l_type = F_RDLCK;
            check_error(fcntl(fd, F_SETLK, &lock) != -1, "fcntl");

            check_error(fseek(f, lock.l_start + lock.l_len, SEEK_SET) != -1, "fseek");
            char tarabe[strlen(buffer) + 1];
            tarabe[strlen(buffer)] = '\0';
            for(int i = 0; i < strlen(buffer); i++){
                tarabe[i] = '#';
            }

            fprintf(f, "%s", tarabe);
        }
    }

    return 0;
}