#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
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
    int _threadErr = threadErr;\
    if(_threadErr > 0){\
        errno = _threadErr;\
        check_error(0, msg);\
    }\
}while(0)

#define MAX_SIZE 8192

int **matrix;
int n, m;
int globalmin;
bool isSet = false;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


typedef struct {
    int row;
} threadArg_t;

void *threadArgFunc (void * arg){
    threadArg_t *args = (threadArg_t *) arg;
    int localmin = matrix[args->row][0];

    for(int i = 1; i < m; i++){
        if(localmin > matrix[args->row][i]){
            localmin = matrix[args->row][i];
        }
    }

    check_thread(pthread_mutex_lock(&lock), "mutex lock");

    if(!isSet){
        globalmin = localmin;
        isSet = true;
    }else if(globalmin > localmin){
        globalmin = localmin;
    }

    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    FILE *f = fopen(argv[1], "r");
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

    pthread_t *tids = malloc(n * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    threadArg_t *args = malloc(n * sizeof(threadArg_t));
    check_error(args != NULL, "malloc");


    for(int i = 0; i < n; i++){
        args->row = i;
        check_thread(pthread_create(&tids[i], NULL, threadArgFunc, (void *) &args[i]), "thread create");
    }

    for(int i = 0; i < n; i++){
        check_thread(pthread_join(tids[i], NULL), "thread join");
    }

    printf("%d\n", globalmin);

    for(int i = 0; i < n; i++){
        free(matrix[i]);
    }

    free(matrix);
    free(tids);
    free(args);
    check_thread(pthread_mutex_destroy(&lock), "mutex destroy");

    return 0;
}