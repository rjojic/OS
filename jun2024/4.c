#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <stdbool.h>


#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "%s\nLINE: %d\n", msg, __LINE__);\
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

int **matrix;
int n;
int *size;
int globalMax;
bool isSet = false;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct 
{
    int row;
} thread_arg_t;

void *threadFunc(void *arg){
    thread_arg_t *args = (thread_arg_t *) arg;

    int localSum = 0;
    for(int i = 0; i < size[args->row]; i++){
        localSum += matrix[args->row][i];
    }

    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    if(!isSet){
        isSet = true;
        globalMax = localSum;
    }else if(globalMax < localSum){
        globalMax = localSum;
    }

    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}

int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    FILE *f = fopen(argv[1], "r");
    check_error(f != NULL, "fopen");

    fscanf(f, "%d", &n);

    matrix = malloc(n * sizeof(int *));
    check_error(matrix != NULL, "malloc");

    size = malloc(n * sizeof(int));
    check_error(size != NULL, "malloc");

    for(int i = 0; i < n; i++){
        fscanf(f, "%d", &size[i]);
        matrix[i] = malloc(size[i] * sizeof(int));
        check_error(matrix[i] != NULL, "malloc");

        for(int j = 0; j < size[i]; j++){
            fscanf(f, "%d", &matrix[i][j]);
        }
    }

    fclose(f);

    pthread_t *tids = malloc(n * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    thread_arg_t *args = malloc(n * sizeof(thread_arg_t));
    check_error(args != NULL, "malloc");

    for(int i = 0; i < n; i++){
        args[i].row = i;
        check_thread(pthread_create(&tids[i], NULL, threadFunc, (void *)&args[i]), "thread create");
    }

    for(int i = 0; i < n; i++){
        check_thread(pthread_join(tids[i], NULL), "thread join");
    }

    printf("%d\n", globalMax);

    return 0;
}