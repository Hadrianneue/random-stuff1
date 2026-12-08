#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int ready = 0;
pthread_mutex_t lock;
pthread_cond_t bell;

void *cook(void *arg) {
    pthread_mutex_lock(&lock);
    while(!ready) {
        pthread_cond_wait(&bell, &lock);
    }
    pthread_mutex_unlock(&lock);
    printf("Chef woke up, ready = %d\n", ready);
    return NULL;
}

int main(void) {
    pthread_t chef;
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&bell, NULL);

    pthread_create(&chef, NULL, cook, NULL);

    usleep(100000);

    pthread_mutex_lock(&lock);
    ready = 1;
    pthread_cond_signal(&bell);
    pthread_mutex_unlock(&lock);

    pthread_join(chef, NULL);

    pthread_cond_destroy(&bell);
    pthread_mutex_destroy(&lock);
    return 0;
}
