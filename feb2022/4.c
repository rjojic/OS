#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ftw.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include <sys/wait.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
    }\
}while(0)

#define MAX_SIZE 1024

int main(int argc, char **argv){
    check_error(argc >= 2, "usage: ./a.out fp1 fp2 ... fpn");

    int pipeFds[2];
    pid_t child;

    int max_lines;
    char *max_file = NULL;
    int counter;
    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");
    size_t size;

    for(int i = 1; i < argc; i++){
        check_error(pipe(pipeFds) != -1, "pipe");
        child = fork();
        check_error(child != -1, "fork");

        if(child == 0){
            //child branch
            check_error(execlp("cat", "cat", argv[i], NULL, NULL) != -1, "execlp");
        }

        int status = 0;
        check_error(waitpid(child, &status, 0) != -1, "waitpid");

        if(WIFEXITED(status)){
            check_error(WEXITSTATUS(status) == EXIT_SUCCESS, "child exited unsuccessfully");
        }else{
            check_error(0, "child exited abnormally");
        }
        printf("\n");

        FILE *f = fopen(argv[i], "r");
        if(f == NULL){
            continue;
        }

        counter = 0;
        while(getline(&buffer, &size, f) != -1){
            counter++;
        }

        if(max_file == NULL){
            max_file = argv[i];
            max_lines = counter;
        }else if(max_lines < counter){
            max_file = argv[i];
            max_lines = counter;
        }
    }

    if(max_file == NULL){
        printf("Neuspeh\n");
    }else{
        printf("%s %d\n", max_file, max_lines);
    }

    free(buffer);
    return 0;
}