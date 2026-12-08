//https://chatgpt.com/s/t_6b14a768afa08191bf7a3ea18dedf115
//https://chatgpt.com/s/t_6b14aece99388191a618e85a7d585ced
#include <stdio.h>
#include <pthread.h>

int plate = 0;
int has_food = 0; // 0 = sem comida, 1 = tem comida

pthread_mutex_t lock;
pthread_cond_t not_empty; // avisa que existe comida
pthread_cond_t not_full;  // avisa que o prato está sem comida

// Cozinheiro (Producer)
void* producer(void* arg) {
    for(int i = 1; i <= 5; i++) {
        pthread_mutex_lock(&lock);

        // Espera enquanto o prato estiver cheio.
        // pthread_cond_wait libera o mutex enquanto espera
        // e readquire o mutex quando acorda.
        while (has_food)
            pthread_cond_wait(&not_full, &lock);

        // Produz um prato.
        plate = i;
        has_food = 1;

        printf("cook made dish %d\n", i);

        // Avisa que existe comida disponível.
        pthread_cond_signal(&not_empty);

        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// Garçom (Consumer)
void* consumer(void* arg) {
    for (int i = 1; i <= 5; i++) {
        pthread_mutex_lock(&lock);

        // Espera enquanto o prato estiver vazio.
        while(!has_food)
            pthread_cond_wait(&not_empty, &lock);

        // Consome o prato.
        printf("server took dish %d\n", plate);
        has_food = 0;

        // Avisa que o prato está vazio.
        pthread_cond_signal(&not_full);

        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    pthread_t cook;
    pthread_t server;

    pthread_mutex_init(&lock, NULL);

    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    // Inicia as duas threads.
    pthread_create(&cook, NULL, producer, NULL);
    pthread_create(&server, NULL, consumer, NULL);

    // Aguarda as duas threads terminarem.
    pthread_join(cook, NULL);
    pthread_join(server, NULL);

    // Libera os recursos.
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);
    pthread_mutex_destroy(&lock);

    return 0;
}
