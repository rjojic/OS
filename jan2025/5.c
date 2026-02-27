#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>

#define NAME_MAX 256

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nFILE: %d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

typedef struct{
    sem_t weekDayWritten;
    char weekDay[NAME_MAX];
} OsInputData;

void *OsGetAddress(char *filepath, int *size){
    int memFd = shm_open(filepath, O_RDWR, 0600);
    check_error(memFd != -1, "shm_open");

    struct stat fileinfo;
    check_error(fstat(memFd, &fileinfo) != -1, "fstat");
    *size = fileinfo.st_size;

    void *addr;
    check_error(mmap(addr, 50, PROT_READ | PROT_WRITE, MAP_SHARED, memFd, 0) != MAP_FAILED, "mmap");
    close(memFd);
    return addr;
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    int size = 0;
    OsInputData *data = (OsInputData *) OsGetAddress(argv[1], &size);

    check_error(sem_wait(&(data->weekDayWritten)) != -1, "sem_wait");
    printf("%s\n", data->weekDay);

    check_error(munmap(data, size) != -1, "munmap");

    return 0;
}