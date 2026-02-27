#include <time.h>
#include <sys/types.h>

#include <stdio.h>
#include <stdlib.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define SECS_IN_DAY (60*60*24)


int main(int argc, char **argv){
    check_error(argc == 2, "usage ./a.out a");
    int a = atoi(argv[1]);

    time_t now = time(NULL);
    now += a*SECS_IN_DAY;
    struct tm *ftime = localtime(&now);
    char *dayname;
    switch(ftime->tm_wday){
        case 0:
            dayname = "nedelja";
            break;
        case 1:
            dayname = "ponedeljak";
            break;
        case 2:
            dayname = "utorak";
            break;
        case 3:
            dayname = "sreda";
            break;
        case 4:
            dayname = "cetvrtak";
            break;
        case 5:
            dayname = "petak";
            break;
        case 6:
            dayname = "subota";
            break;
        default:
            break;
    }

    printf("%s %d\n", dayname, ftime->tm_mday);

    return 0;
}