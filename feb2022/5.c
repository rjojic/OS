#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ftw.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include <sys/mman.h>
#include <semaphore.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
    }\
}while(0)

#define MAX_SIZE 1024

typedef struct{
    sem_t dataReady;
    sem_t operationDone;
    int array[MAX_SIZE];
    int arraySize;
    int result[MAX_SIZE];
} OsInputData;

void *getOsMemoryBlock(char *filepath, int *size){
    struct stat fileinfo;
    check_error(stat(filepath, &fileinfo) != -1, "stat");

    *size = fileinfo.st_size;

    int memFd = shm_open(filepath, O_RDWR, 0600);
    check_error(memFd != -1, "shm_open");

    void *addr;
    check_error(mmap(addr, 50, PROT_READ | PROT_WRITE, MAP_SHARED, memFd, 0) != MAP_FAILED, "mmap");
    close(memFd);

    return addr;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    int size = 0;
    OsInputData *data = (OsInputData *) getOsMemoryBlock(argv[1], &size);
    
    check_error(sem_wait(&(data->dataReady)) != -1, "sem_wait");
    int pos = 0;
    for(int i = 0; i < data->arraySize; i++){
        if(data->array[i] % 2 == 0){
            data->result[pos] = data->array[i];
            pos++;
        }
    }

    check_error(sem_post(&(data->dataReady)) != -1, "sem_post");

    check_error(munmap(data, size) != -1, "munmap");
    return 0;
}