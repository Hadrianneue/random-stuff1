#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

void* square(void* arg) {
    int * value = malloc(sizeof(int));
    if (!value)
        return NULL;
    int n = *(int*)arg;
    *value = n * n;
    return value;   /* pack the number into the pointer */
}

int main(){
    pthread_t t1;
    pthread_t t2;

    void * value1;
    void * value2;
    int v1 = 10;
    int v2 = 20;

    pthread_create(&t1, NULL, square, &v1);
    pthread_create(&t2, NULL, square, &v2);

    pthread_join(t1, &value1);
    pthread_join(t2, &value2);

    printf("t1 returned %d\n", *(int*)value1);
    printf("t2 returned %d\n", *(int*)value2);

    //sleep(1);
    printf("done...!\n");

    return 0;
}
