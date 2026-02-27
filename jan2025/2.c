#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>


#define MAX_SIZE 256
#define RD_END 0
#define WR_END 1

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    char *filepath = malloc(MAX_SIZE * sizeof(char));
    check_error(filepath != NULL, "malloc");

    int pipeChildToParent[2];
    int pipeParentToChild[2];

    check_error(pipe(pipeChildToParent) != -1, "pipe");
    check_error(pipe(pipeParentToChild) != -1, "pipe");

    pid_t child = fork();
    check_error(child != -1, "fork");

    if(child > 0){
        //parent branch
        close(pipeParentToChild[RD_END]);
        close(pipeChildToParent[WR_END]);
        char *filepath = malloc(MAX_SIZE * sizeof(char));
        check_error(filepath != NULL, "malloc");
        printf("enter filepath\n");
        scanf("%s", filepath);

        check_error(write(pipeParentToChild[WR_END], filepath, MAX_SIZE) != -1, "write");
        close(pipeParentToChild[WR_END]);
    }else{
        //child branch
        close(pipeParentToChild[WR_END]);
        close(pipeChildToParent[RD_END]);
        char *filepath = malloc(MAX_SIZE * sizeof(char));
        check_error(filepath != NULL, "malloc");

        check_error(read(pipeParentToChild[RD_END], filepath, MAX_SIZE) != -1, "read");
        FILE *f = fopen(filepath, "r");
        check_error(f != NULL, "fopen");

        char *buffer = malloc(MAX_SIZE * sizeof(char));
        check_error(buffer != NULL, "malloc");

        int counter = 0;
        size_t size;
        while(getline(&buffer, &size, f) != -1){
            counter ++;
            errno = 0;
        }
        check_error(errno == 0, "getline");
        fclose(f);
        f = fdopen(pipeChildToParent[WR_END], "w");

        check_error(f != NULL, "fdopen");

        fprintf(f, "%d", counter);
        fclose(f);
        free(buffer);
        free(filepath);

        exit(EXIT_SUCCESS);
    }

    FILE *f = fdopen(pipeChildToParent[RD_END], "r");
    check_error(f != NULL, "fdopen");

    int counter;
    fscanf(f, "%d", &counter);
    fclose(f);
    
    int status = 0;
    check_error(waitpid(child, &status, 0) != -1, "waitpid");

    if(WIFEXITED(status)){
        if(WEXITSTATUS(status) == EXIT_FAILURE){
            check_error(0, "child exited unsuccessfully");
        }
    }else{
        check_error(0, "child exited abnormally");
    }

    printf("%d\n", counter);

    exit(EXIT_FAILURE);
}