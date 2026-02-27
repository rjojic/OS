#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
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

char *filepath;

void sigHandler(int sigint){
    struct stat sb;
    check_error(stat(filepath, &sb) != -1, "stat");

    switch (sigint)
    {
    case SIGUSR1:
        printf("%ld\n", sb.st_size);       
        break;

    case SIGUSR2:
        struct tm *ltime = localtime(&sb.st_mtime);
        printf("%d\n", ltime->tm_mday);
        break;

    case SIGQUIT:
        exit(EXIT_SUCCESS);
        break;

    default:
        break;
    }
}


int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    pid_t pid = getpid();
    printf("PID: %d\n", pid);

    filepath = malloc(MAX_SIZE);
    check_error(filepath != NULL, "malloc");

    check_error(signal(SIGUSR1, sigHandler) != SIG_ERR, "signal");
    check_error(signal(SIGUSR2, sigHandler) != SIG_ERR, "signal");
    check_error(signal(SIGQUIT, sigHandler) != SIG_ERR, "signal");

    while (1)
    {
        scanf("%s", filepath);
        pause();    
    }

    free(filepath);
    return 0;
}