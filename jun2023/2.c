#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <errno.h>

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

    char filepath[MAX_SIZE];
    int pipeFds[2];
    pid_t child;
    int allfilesnum = 0;
    
    while(true){
        scanf("%s", filepath);
        if(strcmp(filepath, "0") == 0){
            break;
        }

        check_error(pipe(pipeFds) != -1, "pipe");
        child = fork();
        if(child == 0){
            //child branch
            close(pipeFds[RD_END]);
            FILE *f = fopen(filepath, "r");
            FILE *toParent = fdopen(pipeFds[WR_END], "w");
            check_error(toParent != NULL, "fdopen");
            if(f == NULL){
                fprintf(toParent, "%d", 0);
                exit(EXIT_SUCCESS);
            }
            char *buffer = malloc(MAX_SIZE);
            check_error(buffer != NULL, "malloc");
            size_t size;
            int counter = 0;
            while(getline(&buffer, &size, f) != -1){
                counter++;
                errno = 0;
            }
            check_error(errno == 0, "getline");
            fprintf(toParent, "%d", counter);
            fclose(f);
            fclose(toParent);
            free(buffer);
            exit(EXIT_SUCCESS);
        }
        close(pipeFds[WR_END]);
        int status = 0;
        FILE *fromChild = fdopen(pipeFds[RD_END], "r");
        check_error(fromChild != NULL, "fdopen");

        check_error(waitpid(child, &status, 0) != -1, "waitpid");
        if(WIFEXITED(status)){
            check_error(WEXITSTATUS(status) == EXIT_SUCCESS, "child exited unsuccessfully");
        }else{
            check_error(0, "child exited abnormally");
        }

        int linesnum;
        fscanf(fromChild, "%d", &linesnum);

        allfilesnum += linesnum;
        fclose(fromChild);
    }

    printf("%d\n", allfilesnum);

    return 0;
}