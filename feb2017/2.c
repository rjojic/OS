#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h>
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

typedef struct{
    int column;
} threadArtg_t;


int **matrix;
int n, m;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
int globalMax;
bool isSet = false;


void *threadFunc (void *arg){
    threadArtg_t *args = (threadArtg_t *) arg;
    int localsum = 0;

    for(int i = 0; i < n; i++){
        localsum += matrix[i][args->column];
    }

    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    if(!isSet){
        globalMax = localsum;
        isSet = true;
    }else if(globalMax < localsum){
        globalMax = localsum;
    }
    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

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
        for(int j  = 0; j < m; j++){
            fscanf(f, "%d", &matrix[i][j]);
        }
    }

    fclose(f);
    pthread_t *tids = malloc(m * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    threadArtg_t *args = malloc(m * sizeof(threadArtg_t));
    check_error(args != NULL, "malloc");

    for(int j = 0; j < m; j++){
        args[j].column = j;
        check_thread(pthread_create(&tids[j], NULL, threadFunc, (void *) &args[j]), "thread create");
    }

    for(int j = 0; j < m; j++){
        check_thread(pthread_join(tids[j], NULL), "thread join");
    }

    printf("%d\n", globalMax);

    for(int i = 0; i < n; i++){
        free(matrix[i]);
    }
    free(matrix);
    free(tids);
    free(args);

    return 0;
}