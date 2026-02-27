#include <stdio.h>
#include <stdlib.h>

#include <signal.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

int count1 = 0;
int count2 = 0;
bool shouldTerminate = false;

void sighandler(int signum){
    switch (signum)
    {
    case SIGUSR1:
        count1++;
        break;

    case SIGUSR2:
        count2++;
        break;

    case SIGTERM:
        shouldTerminate = true;
        break;
    
    default:
        break;
    }
}

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    pid_t pid = getpid();

    check_error(signal(SIGUSR1, sighandler) != SIG_ERR, "signal");
    check_error(signal(SIGUSR2, sighandler) != SIG_ERR, "signal");
    check_error(signal(SIGTERM, sighandler) != SIG_ERR, "signal");
    
    printf("PID: %d\n", pid);
    do{
        pause();
    }while(!shouldTerminate);

    printf("%d %d\n", count1, count2);

    return 0;
}