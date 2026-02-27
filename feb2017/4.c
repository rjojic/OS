#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE:%d\n", msg, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 256

typedef struct{
    sem_t inDataReady;
    sem_t outDataReady;
    char s[MAX_SIZE];
} OsInputData;

void *osGetMemoryBlock(char *filepath, int *size){
    int memFd = shm_open(filepath, O_RDWR, 0600);
    check_error(memFd != -1, "shm_open");

    struct stat fileinfo;
    check_error(fstat(memFd, &fileinfo) != -1, "fstat");

    *size = fileinfo.st_size;

    OsInputData *data = malloc(sizeof(OsInputData));
    check_error(data != NULL, "malloc");

    void *addr;
    check_error((addr = mmap(0, *size, PROT_READ|PROT_WRITE, MAP_SHARED, memFd, 0)) != MAP_FAILED, "mmap");
    close(memFd);

    return addr;
}

int main(int argc, char **argv){
    check_error(argc == 3, "usage: ./a.out filepath num");

    int factor = atoi(argv[2]);
    int size = 0;
    OsInputData *data = osGetMemoryBlock(argv[1], &size);

    check_error(sem_wait(&(data->inDataReady)) != -1, "sem_wait");

    for(int i = 0; data->s[i] != 0; i++){
        data->s[i] = (data->s[i] + factor) % 128;
    }

    check_error(sem_post(&(data->outDataReady)) != -1, "sem_post");

    check_error(munmap(data, size) != -1, "munmap");

    exit(EXIT_SUCCESS);
}