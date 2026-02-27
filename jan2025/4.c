#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_SIZE 256

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nFILE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

bool shouldterminate = false;
char filepath[MAX_SIZE];

void sigHandler(int signum){
    switch (signum)
    {
    case SIGUSR1:
        struct stat fileinfo;
        check_error(stat(filepath, &fileinfo) != -1, "stat");
        printf("%ld\n", fileinfo.st_size);
        break;

    case SIGQUIT:
        exit(EXIT_SUCCESS);
        break;
    
    default:
        break;
    }

    return ;
}


int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");
    printf("PID: %d\n", getpid());
    check_error(signal(SIGUSR1, sigHandler) != SIG_ERR, "signal");
    check_error(signal(SIGQUIT, sigHandler) != SIG_ERR, "signal");

    while(true){
        scanf("%s", filepath);
        pause();
    }

    return 0;
}
