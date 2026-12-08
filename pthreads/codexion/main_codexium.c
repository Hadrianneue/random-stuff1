#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

int number_of_coders = 3;
int time_to_burnout = 1000;
int time_to_compile = 1000;
int time_to_debug = 1000;
int time_to_refactor = 1000;
int number_of_compiles_required = 10;
int dongle_cooldown = 100;
char * scheduler = "fifo";

typedef struct s_dongle {
    pthread_mutex_t mutex;
    int dongle[2];
} t_dongle;

typedef struct s_coder {
    pthread_t coder;
    int id;
} t_coder;

typedef struct s_coders {
    t_dongle * dongles;
    t_coder * coder;
} t_coders;

void *work(void *arg) {
    t_coders *c = (t_coders*)arg;
    if (number_of_coders > 1)
    {
        pthread_mutex_lock(&c->dongles->mutex);
        c->dongles->dongle[0] = 1;
        c->dongles->dongle[0] = 1;
        printf("# %d has taken a dongle\n", c->coder->id);
    }
    pthread_mutex_unlock(&c->dongles->mutex);

    return NULL;
}

int main() {
    t_coders coders;
    coders.coder = malloc(sizeof(t_coder) * number_of_coders);
    coders.dongles = malloc(sizeof(t_dongle));
    coders.dongles->dongle[0] = 0;
    coders.dongles->dongle[1] = 0;

    pthread_mutex_init(&coders.dongles->mutex, NULL);

    for (int i = 0; i < number_of_coders; i++)
    {
        pthread_create(&coders.coder[i].coder, NULL, work, &coders);
        coders.coder->id = i + 1;
    }

    for (int i = 0; i < number_of_coders; i++)
        pthread_join(coders.coder[i].coder, NULL);

    pthread_mutex_destroy(&coders.dongles->mutex);

    return 0;
}
