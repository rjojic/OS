#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <pwd.h>
#include <fcntl.h>
#include <grp.h>
#include <unistd.h>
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

#define RD_END 0
#define WR_END 1
#define MAX_SIZE 256

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    int pipeFds[2];
    check_error(pipe(pipeFds) != -1, "pipe");

    pid_t child = fork();
    check_error(child != -1, "fork");

    if(child == 0){
        //child branch
        close(pipeFds[RD_END]);
        check_error(dup2(pipeFds[WR_END], STDOUT_FILENO) != -1, "dup2");

        check_error(execlp("pwd", "pwd", NULL) != -1, "execlp");
    }

    close(pipeFds[WR_END]);
    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");

    FILE *f = fdopen(pipeFds[RD_END], "r");
    check_error(f != NULL, "fdopen");

    int status = 0;
    check_error(waitpid(child, &status, 0) != -1, "waitpid");

    if(WIFEXITED(status)){
        check_error(WEXITSTATUS(status) == EXIT_SUCCESS, "child exited unsuccessfully");
    }else{
        check_error(0, "child exited abnormally");
    }

    fscanf(f, "%s", buffer);

    fclose(f);
    printf("%ld\n", strlen(buffer));
    free(buffer);

    return 0;
}