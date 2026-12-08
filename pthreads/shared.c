#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t mtx;

void *increment(void *arg) {
    int i = 0;
    while (i < 1000000) {
        pthread_mutex_lock(&mtx);
        counter = counter + 1;
        i++;
        //printf("inside increment %d\n", counter);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

int main() {
    pthread_t t1;
    pthread_t t2;

    pthread_mutex_init(&mtx, NULL);
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&mtx);
    printf("counter is %d\n", counter);

    return 0;
}
