#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 128
#define RD_END 0
#define WR_END 1

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    char dirname[MAX_SIZE];
    scanf("%s", dirname);

    int pipeFds[2];
    check_error(pipe(pipeFds) != -1, "pipe");

    pid_t child = fork();
    check_error(child != -1, "fork");

    if(child == 0){
        //child branch

        int oldumask = umask(0);
        check_error(mkdir(dirname, 0777) != -1, "mkdir");
        umask(oldumask);
        exit(EXIT_SUCCESS);
    }

    int status = 0;
    check_error(waitpid(child, &status, 0) != -1, "waitpid");

    if(WIFEXITED(status)){
        check_error(WEXITSTATUS(status) == EXIT_SUCCESS, "child exited unsuccessfully");
    }else{
        check_error(0, "child exited abnormally");
    }

    exit(EXIT_SUCCESS);
}