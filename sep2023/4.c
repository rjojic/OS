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

typedef struct {
    int num;
} thread_arg_t;

int globalSum = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *threadFunc(void *arg){
    thread_arg_t *args = (thread_arg_t *)arg;

    int localSum = 0;
    int num = args->num;

    if(num < 0){
        num *= -1;
    }
    while(num != 0){
        localSum += num % 10;
        num /= 10;
    }

    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    globalSum += localSum;
    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");

    return NULL;
}


int main(int argc, char **argv){
    int n;
    scanf("%d", &n);
    int arr[n];
    void *retAddrs[n];
    for(int i = 0; i < n; i++){
        scanf("%d", &arr[i]);
    }

    thread_arg_t *args = malloc(n * sizeof(thread_arg_t));
    check_error(args != NULL, "malloc");

    pthread_t *tids = malloc(n * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    for(int i = 0; i < n; i++){
        args[i].num = arr[i];
        check_thread(pthread_create(&tids[i], NULL, threadFunc, (void *) &args[i]), "pthread create");
    }

    for(int i = 0; i < n; i++){
        check_thread(pthread_join(tids[i], NULL), "pthread join");
    }

    printf("%d\n", globalSum);

    free(tids);
    free(args);
    return 0;
}