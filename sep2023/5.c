#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <pwd.h>
#include <fcntl.h>
#include <grp.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include <semaphore.h>
#include <stdbool.h>
#include <sys/mman.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define MAX_SIZE 1024

typedef struct{
    sem_t dataReady;
    sem_t operationDone;
    char array[MAX_SIZE];
    int resultSize;
    char result[MAX_SIZE];
} OsInputData;

void *getAddress(char *filepath, int *size){
    struct stat fileinfo;
    int memFd = shm_open(filepath, O_RDWR, 0600);
    check_error(memFd != -1, "shm_open");

    check_error(fstat(memFd, &fileinfo) != -1, "fstat");
    *size = fileinfo.st_size;

    void *addr;
    check_error(mmap(addr, 50, PROT_READ | PROT_WRITE, MAP_SHARED, memFd, 0) != MAP_FAILED, "mmap");

    return addr;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");
    int size;
    OsInputData *data = (OsInputData *) getAddress(argv[1], &size);

    check_error(sem_wait(&(data->dataReady)) != -1, "sem_wait");

    int n = strlen(data->array);
    data->resultSize = 0;
    bool numFound = false;
    for(int i = 0; i < n; i++){
        if(data->array[i] >= '0' && data->array[i] <= '9'){
            data->result[data->resultSize] = data->array[i];
            data->resultSize++;
            numFound = true;
        }
    }

    if(!numFound){
        data->resultSize = -1;
    }
    check_error(sem_post(&(data->operationDone)) != -1, "sem_post");
    printf("%d\n", data->resultSize);

    check_error(munmap(data, size) != -1, "munmap");

    return 0;
    
}