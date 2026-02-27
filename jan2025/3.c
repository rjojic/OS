#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <errno.h>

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
    int _threadErr =  threadErr;\
    if(_threadErr > 0){\
        errno = _threadErr;\
        check_error(0, msg);\
    }\
}while(0)

int **matrix;
int n, m;
bool isSet = false;
int globalMax;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct{
    int column;
} pthread_arg_t;

void *pthread_func(void *arg){
    pthread_arg_t *args = (pthread_arg_t *) arg;

    int localSum = 0;

    for(int i = 0; i < n; i++){
        localSum += matrix[i][args->column];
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
    check_error(argc == 2, "usage: filepath: ./a.out filepath");

    FILE *f = fopen(argv[1], "r");
    check_error(f != NULL, "fopen");

    fscanf(f, "%d %d", &n, &m);

    matrix = malloc(n * sizeof(int *));
    check_error(matrix != NULL, "malloc");

    for(int i = 0; i < n; i++){
        matrix[i] = malloc(m * sizeof(int));
        check_error(matrix[i] != NULL, "malloc");
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            fscanf(f, "%d", &matrix[i][j]);
        }
    }

    pthread_t *tids = malloc(m * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    pthread_arg_t *args = malloc(m * sizeof(pthread_arg_t));
    check_error(args != NULL, "malloc");

    for(int j = 0; j < m; j++){
        args[j].column = j;
        check_thread(pthread_create(&tids[j], NULL, pthread_func, (void *) &args[j]), "pthread create");
    }

    for(int j = 0; j < m; j++){
        check_thread(pthread_join(tids[j], NULL), "pthread join");
    }

    printf("%d\n", globalMax);
    fclose(f);
    free(tids);
    free(args);

    for(int i = 0; i < n; i++){
        free(matrix[i]);
    }

    free(matrix);

    return 0;
}