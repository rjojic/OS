#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <utime.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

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
time_t t;

void stampajdozvole(struct stat sb){
    char *dozvole = malloc(11);
    for(int i = 0; i < 10; i++){
        dozvole[i] = '-';
    }
    dozvole[10] = '\0';
    
    if(S_ISDIR(sb.st_mode)){
        dozvole[0] = 'd';
    }
    if(sb.st_mode & S_IRUSR){
        dozvole[1] = 'r';
    }
    if(sb.st_mode & S_IWUSR){
        dozvole[2] = 'w';
    }
    if(sb.st_mode & S_IXUSR){
        dozvole[3] = 'x';
    }
    if(sb.st_mode & S_IRGRP){
        dozvole[4] = 'r';
    }
    if(sb.st_mode & S_IWGRP){
        dozvole[5] = 'w';
    }
    if(sb.st_mode & S_IXGRP){
        dozvole[6] = 'x';
    }
    if(sb.st_mode & S_IROTH){
        dozvole[7] = 'r';
    }
    if(sb.st_mode & S_IWOTH){
        dozvole[8] = 'w';
    }
    if(sb.st_mode & S_IXOTH){
        dozvole[9] = 'x';
    }

    printf("%s\n", dozvole);
    free(dozvole);
}

void sigHandler(int signum){
    switch (signum)
    {
    case SIGUSR1:
        struct stat fileinfo;
        check_error(stat(filepath, &fileinfo) != -1, "stat");
        stampajdozvole(fileinfo);
        break;

    case SIGUSR2:
        struct utimbuf tmp;
        tmp.actime = time(NULL);
        tmp.modtime = t;
        check_error(utime(filepath, &tmp) != -1, "utime");
        break;
    
    case SIGQUIT:
        exit(EXIT_SUCCESS);
        break;

    default:
        break;
    }
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out secs");

    t = atol(argv[1]);
    pid_t pid = getpid();

    printf("PID: %d\n", pid);

    check_error(signal(SIGUSR1, sigHandler) != SIG_ERR, "signal");
    check_error(signal(SIGUSR2, sigHandler) != SIG_ERR, "signal");
    check_error(signal(SIGQUIT, sigHandler) != SIG_ERR, "signal");

    filepath = malloc(MAX_SIZE);

    while(1){
        scanf("%s", filepath);
        pause();
    }

    free(filepath);
    return 0;
}