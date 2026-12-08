#include <stdio.h>
#include <pthread.h>

int counter = 0;
int total = 20;
pthread_mutex_t mutex;

void *work(void *arg) {
    int id = (int)(long)arg;
    pthread_mutex_lock(&mutex);
    counter += 1;
    printf("worker (%d) has incremented counter %d\n", id, counter);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    pthread_t programmers[total];

    pthread_mutex_init(&mutex, NULL);
    for (int i = 0; i < total; i++)
        pthread_create(&programmers[i], NULL, work, (void*)(long)i);

    for (int i = 0; i < total; i++)
        pthread_join(programmers[i], NULL);

    pthread_mutex_destroy(&mutex);

    return 0;
}
