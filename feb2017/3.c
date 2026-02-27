#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE (256)
#define RD_END 0
#define WR_END 1

char *str2l(char *arg){
    int n = strlen(arg);
    for(int i = 0; i < n; i++){
        if(arg[i] >= 'A' && arg[i] <= 'Z'){
            arg[i] = arg[i] + 'a' - 'A';
        }
    }
    char *retval = malloc((n+1) * sizeof(char));
    if(retval == NULL){
        return NULL;
    }
    strcpy(retval, arg);

    return retval;
}

char *str2u(char *arg){
    int n = strlen(arg);
    for(int i = 0; i < n; i++){
        if(arg[i] >= 'a' && arg[i] <= 'z'){
            arg[i] = arg[i] - 'a' + 'A';
        }
    }
    char *retval = malloc((n+1) * sizeof(char));
    if(retval == NULL){
        return NULL;
    }
    strcpy(retval, arg);
    return retval;
}

char *strmirror(char *arg){
    int n = strlen(arg);
    char *retval = malloc((n+1) * sizeof(char));
    if(retval == NULL){
        return NULL;
    }

    retval[n] = '\0';
    for(int i = 0; i < n; i++){
        retval[i] = arg[n-1-i];
    }
    return retval;
}

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    char buffer[MAX_SIZE];
    char command;

    while(true){
        scanf("%s", buffer);
        if(strcmp(buffer, "0") == 0){
            break;
        }
        scanf(" %c", &command);

        int pipeFds[2];
        check_error(pipe(pipeFds) != -1, "pipe");

        pid_t child = fork();
        check_error(child != -1, "fork");

        if(child == 0){
            //child branch
            close(pipeFds[RD_END]);
            char *retval;

            switch (command)
            {
            case 'l':
                retval = str2l(buffer);
                break;
            
            case 'u':
                retval = str2u(buffer);
                break;

            case 'r':
                retval = strmirror(buffer);
                break;

            default:
                break;
            }

            check_error(retval != NULL, "malloc");
            check_error(write(pipeFds[WR_END], retval, MAX_SIZE) != -1, "write");
            free(retval);
            close(pipeFds[WR_END]);
            exit(EXIT_SUCCESS);
        }

        int status = 0;
        check_error(waitpid(child, &status, 0) != -1, "waitpid");
        close(pipeFds[WR_END]);

        if(WIFEXITED(status)){
            if(WEXITSTATUS(status) != EXIT_SUCCESS){
                check_error(0, "child exited unsuccessfully");
            }
        }else{
            check_error(0, "child exited abnormally");
        }

        char *retval = malloc(MAX_SIZE * sizeof(char));
        check_error(read(pipeFds[RD_END], retval, MAX_SIZE) != -1, "read");

        printf("%s\n", retval);

        close(pipeFds[RD_END]);
        free(retval);
    }

    return 0;
}