#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>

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
    check_error(argc == 3, "usage: ./a.out filepath1 filepath2");
    int fdin = open(argv[1], O_RDONLY);
    check_error(fdin != -1, "open");

    int fdout = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC);
    check_error(fdout != -1, "open");

    FILE *fin = fdopen(fdin, "r");
    check_error(fin != NULL, "fdopen");

    FILE *fout = fdopen(fdout, "w");
    check_error(fout != NULL, "fdopen");

    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");
    size_t size;
    struct flock lock;
    int counter = 0;
    while (getline(&buffer, &size, fin) != -1)
    {
        lock.l_start = ftell(fin);
        lock.l_len = -strlen(buffer);
        lock.l_type = F_RDLCK;
        lock.l_whence = SEEK_SET;

        check_error(fcntl(fdin, F_GETLK, &lock) != -1, "fcntl");

        if(lock.l_type != F_UNLCK){
            errno = 0;
            continue;
        }

        fprintf(fout, "%s", buffer);
        counter++;

        errno = 0;
    }

    check_error(errno == 0, "getline");

    printf("%d\n", counter);

    fclose(fin);
    fclose(fout);
    free(buffer);
    check_error(chmod(argv[2], 0777) != -1, "chmod");

    return 0;
    
}