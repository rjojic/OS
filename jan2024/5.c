#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <string.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

#define check_thread(threadErr, msg)\
do{\
    int _threadErr = threadErr;\
    if(_threadErr > 0){\
        errno = _threadErr;\
        check_error(0, msg);\
    }\
}while(0)

#define MAX_SIZE 128

typedef struct{
    char *filepath;
} thread_arg_t;

int globalSum = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *threadFunc(void *arg){
    thread_arg_t *args = (thread_arg_t *) arg;
    FILE *f = fopen(args->filepath, "r");
    check_error(f != NULL, "fopen");

    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");
    int localSum = 0;

    while(fscanf(f, "%s", buffer) != EOF){
        localSum += strlen(buffer);
    }

    free(buffer);
    fclose(f);
    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    globalSum += localSum;
    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}

int main(int argc, char **argv){
    check_error(argc == 1, "usage: ./a.out");

    char *filepath = malloc(MAX_SIZE);
    int arr_size = 10;
    int counter = 0;
    check_error(filepath != NULL, "malloc");

    char **filepaths = malloc(arr_size * sizeof(char *));
    check_error(filepaths != NULL, "malloc");

    while(scanf("%s", filepath) != EOF){
        filepaths[counter] = malloc(MAX_SIZE);
        check_error(filepaths[counter] != NULL, "malloc");
        strcpy(filepaths[counter], filepath);
        counter++;

        if(counter == arr_size){
            arr_size *= 2;
            filepaths = realloc(filepaths, arr_size);
            check_error(filepaths != NULL, "realloc");
        }
    }

    thread_arg_t *args = malloc(counter * sizeof(thread_arg_t));
    check_error(args != NULL, "malloc");

    pthread_t *tids = malloc(counter * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    for(int i = 0; i < counter; i++){
        args[i].filepath = filepaths[i];
        check_thread(pthread_create(&tids[i], NULL, threadFunc, (void *)&args[i]), "pthread_create");
    }

    for(int i = 0; i < counter; i++){
        check_thread(pthread_join(tids[i], NULL), "pthread_join");
    }

    printf("%d\n", globalSum);

    for(int i = 0; i < counter; i++){
        free(filepaths[i]);
    }

    free(filepaths);
    free(filepath);
    free(args);
    free(tids);

    check_thread(pthread_mutex_destroy(&lock), "mutex destroy");

    return 0;
}