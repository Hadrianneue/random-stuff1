#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_monitor
{
    int thread;
} t_monitor;

typedef struct s_coder
{
    int thread;
    int dongle;
    struct s_coder *next;
} t_coder;

int main(int argc, char **argv) {
    int number_of_coders = atoi(argv[1]);
    int time_to_burnout = atoi(argv[2]);
    int time_to_compile = atoi(argv[3]);
    int time_to_debug = atoi(argv[4]);
    int time_to_refactor = atoi(argv[5]);
    int number_of_compiles_required = atoi(argv[6]);
    int dongle_cooldown = atoi(argv[7]);
    char * scheduler = argv[8];

    t_coder *coders = malloc(sizeof(t_coder) * number_of_coders);

    free(coders);

    return 0;
}
