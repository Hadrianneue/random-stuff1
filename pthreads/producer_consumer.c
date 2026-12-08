#include <stdio.h>
#include <pthread.h>

int plate = 0;
int has_food = 0; // variavel de comunicacao entre trabalhadores
                  // tem comida ou nao? se nao faz, se sim espera
pthread_mutex_t lock;
pthread_cond_t not_empty; // condicional para fazer o garcon esperar
pthread_cond_t not_full; // condicional para fazer o cozinheiro esperar


// trabalhor cozinheiro, nesse exemplo ele faz 5 pratos
// primeiro ele trava o acesso
// e espera a notificacao se tem comida
// se tiver comida entao ele nao precisa fazer nada...
// ... espera e libera a thread

// se nao tiver comida...
// ... o garcon em paralelo ja sabe quando tem comida...
// ... ele serve, diz que nao tem comida, notifica o cozinheiro
// e libera a thread


// agora que nao tem comida, faz o prato
// diz que tem comida pronta
// notifica que nao esta vazio
// e libera a thread
void* producer(void* arg) {
    for(int i = 1; i <= 5; i++) {
        pthread_mutex_lock(&lock);
        while (has_food)
            pthread_cond_wait(&not_full, &lock);
        plate = i;
        has_food = 1;
        printf("cook made dish %d\n", i);
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 1; i <= 5; i++) {
        pthread_mutex_lock(&lock);
        while(!has_food)
            pthread_cond_wait(&not_empty, &lock);
        printf("server took dish %d\n", plate);
        has_food = 0;
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    // dois trabalhadores, cozinheiro e garcon, cada um uma thread
    pthread_t cook;
    pthread_t server;

    pthread_mutex_init(&lock, NULL);

    // iniciar das variaveis condicionais
    // para notificar os trabalhadores
    //o cozinheiro precisa notificar que fez algo (nao vazio).
    //o garcon precisa notificar que esta disponivel (nao cheio).
    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    //iniciar os trabalhadores
    pthread_create(&cook, NULL, producer, NULL);
    pthread_create(&server, NULL, consumer, NULL);

    // fazer a thread main esperar por eles
    pthread_join(cook, NULL);
    pthread_join(server, NULL);

    // lembrar de destruir as variaveis condicionais e a tranca.
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);
    pthread_mutex_destroy(&lock);

    return 0;
}


