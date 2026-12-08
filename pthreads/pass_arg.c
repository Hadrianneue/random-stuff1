#include "stdio.h"
#include "pthread.h"

void *args(void *arg) {
    printf("received value: %d\n", *(int*)arg);
    return NULL;
}

int main(){
    pthread_t p1;
    pthread_t p2;

    int v1 = 10;
    int v2 = 12;

    pthread_create(&p1, NULL, args, &v1);
    pthread_create(&p2, NULL, args, &v2);

    pthread_join(p1, NULL);
    pthread_join(p2, NULL);

    return 0;
}
