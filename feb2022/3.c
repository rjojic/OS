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

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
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


typedef struct {
    int row;
} thread_arg_t;

int n, m;
float **matrix;
float globalMax = 0;
int row_max, column_max;
bool isSet = false;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *threadFunc(void *arg){
    thread_arg_t *args = (thread_arg_t *) arg;

    int localMax = matrix[args->row][0];
    int local_column = 0;

    for(int j = 1; j < m; j++){
        if(matrix[args->row][j] > localMax){
            localMax = matrix[args->row][j];
            local_column = j;
        }
    }

    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    if(!isSet){
        row_max = args->row;
        column_max = local_column;
        globalMax = localMax;
        isSet = true;
    }else if(globalMax < localMax){
        row_max = args->row;
        column_max = local_column;
        globalMax = localMax;
    }

    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");

    FILE *f = fopen(argv[1], "r");
    check_error(f != NULL, "fopen");

    fscanf(f, "%d %d", &n, &m);

    matrix = malloc(n * sizeof(float *));
    check_error(matrix != NULL, "malloc");

    for(int i = 0; i < n; i++){
        matrix[i] = malloc(m * sizeof(float));
        check_error(matrix[i] != NULL, "malloc");

        for(int j = 0; j < m; j++){
            fscanf(f, "%f", &matrix[i][j]);
        }
    }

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

    fclose(f);
    free(tids);
    free(args);

    for(int i = 0; i < n; i++){
        free(matrix[i]);
    }
    free(matrix);

    check_thread(pthread_mutex_destroy(&lock), "mutex destroy");

    printf("%f %d %d\n", globalMax, row_max, column_max);

    return 0;
}