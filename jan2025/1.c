#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <pwd.h>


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

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    struct stat fileinfo;
    check_error(fstat(fd, &fileinfo) != -1, "fileinfo");

    size_t size = fileinfo.st_size;
    char type = 'n';
    if(S_ISREG(fileinfo.st_mode)){
        type = 'r';
    }else if (S_ISDIR(fileinfo.st_mode)){
        type = 'd';
    }else if (S_ISFIFO(fileinfo.st_mode)){
        type = 'p';
    }else if (S_ISLNK(fileinfo.st_mode)){
        type = 'l';
    }else if (S_ISSOCK(fileinfo.st_mode)){
        type = 's';
    }else if (S_ISCHR(fileinfo.st_mode)){
        type = 'c';
    }else if (S_ISBLK(fileinfo.st_mode)){
        type = 'b';
    }

    struct passwd *pw = getpwuid(fileinfo.st_uid);
    check_error(pw != NULL, "getpwuid");

    printf("%c %ld %s\n", type, size, pw->pw_name);
    return 0;
}