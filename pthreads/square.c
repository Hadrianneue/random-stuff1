#include <stdio.h>
#include <pthread.h>

void *square(void *arg) {
    int value = (int)(long)arg;
    int result = value * value;
    return (void*)(long)result;
}

int main() {
    pthread_t t1;

    int v1 = 9;
    void * result;

    pthread_create(&t1, NULL, square, (void*)(long)v1);
    pthread_join(t1, &result);
    printf("thread returned: %d\n", (int)(long)result);

    return 0;
}
