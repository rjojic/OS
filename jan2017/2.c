#include <stdio.h>
#include <stdlib.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define RD_END 0
#define WR_END 1
#define MAX_SIZE 8192

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    int pipeFds[2];
    check_error(pipe(pipeFds) != -1, "pipe");

    pid_t child = fork();
    check_error(child != -1, "fork");

    if(child == 0){
        //child branch
        close(pipeFds[RD_END]);
        check_error(dup2(STDOUT_FILENO, pipeFds[WR_END]) != -1, "dup2");

        check_error(execlp("stat", "stat", argv[1], NULL) != -1, "execlp");
    }

    close(pipeFds[WR_END]);
    char buffer[MAX_SIZE];

    check_error(read(pipeFds[WR_END], buffer, MAX_SIZE) != -1, "read");


    int status = 0;
    check_error(waitpid(child, &status, 0) != -1, "wait failed");

    if(WIFEXITED(status)){
        if(WEXITSTATUS(status) != EXIT_SUCCESS){
            check_error(0, "child exited unsuccessfully");
        }
    }else{
        check_error(0, "child exited abnormally");
    }

    int size;
    sscanf(buffer, "%d", &size);
    
    printf("%d\n", size);
    return 0;
}