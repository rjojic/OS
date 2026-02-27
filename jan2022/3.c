#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <string.h>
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

int letterNum = 0, maxNum;
char maxChar;
bool isSet = false;
char *filepath;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct{
    char chr;
} t_arg_t;

void *threadFunc(void *arg){
    t_arg_t *args = (t_arg_t *) arg;
    int counter = 0;
    FILE *f = fopen(filepath, "r");
    check_error(f != NULL, "fopen");
    char next;

    while((next = fgetc(f)) != EOF){
        if(args->chr == next || args->chr == next + 'A' - 'a'){
            counter++;
        }
    }

    fclose(f);

    check_thread(pthread_mutex_lock(&lock), "mutex lock");
    if(!isSet){
        maxChar = args->chr;
        maxNum = counter;
        isSet = true;
    }else if(maxNum < counter){
        maxNum = counter;
        maxChar = args->chr;
    }

    letterNum += counter;
    check_thread(pthread_mutex_unlock(&lock), "mutex unlock");
    void *retval = (void *) &counter;
    return retval;
}


int main(int argc, char **argv){
    check_error(argc == 2, "usage: ./a.out filepath");
    int n = 'z' - 'a' + 1;
    int counters[n];
    filepath = argv[1];

    t_arg_t *args = malloc(n * sizeof(t_arg_t));
    check_error(args != NULL, "malloc");

    pthread_t *tids = malloc(n * sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    for(int i = 0; i < n; i++){
        args[i].chr = 'a' + i;
        check_thread(pthread_create(&tids[i], NULL, threadFunc, (void *)&args[i]), "pthread create");
    }

    void *tmp;
    int *inttmp;
    for(int i = 0; i < n; i++){
        check_thread(pthread_join(tids[i], &tmp), "pthread join");
        inttmp = (int *) tmp;
        counters[i] = *inttmp;
    }

    printf("%d %c %d\n", letterNum, maxChar, maxNum);

    for(int i = 0; i < n; i++){
        printf("%c: %d\n", 'a' + i, counters[i]);
    }

    return 0;
}