#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_args
{
    int number_of_coders;
    unsigned int time_to_burnout; //milliseconds
    unsigned int time_to_compile; //milliseconds
    unsigned int time_to_debug; //milliseconds
    unsigned int time_to_refactor; //milliseconds
    int number_of_compiles_required;
    unsigned int dongle_cooldown; //milliseconds
    char * scheduler;
} t_args;

typedef struct s_monitor
{
    pthread_t thread;
} t_monitor;

typedef struct s_coder
{
    pthread_t thread;
    int dongle;
    struct s_coder *next;
} t_coder;

int main(int argc, char **argv) {
    // o total de args eh 8, mais o nome do programa, todos necessarios.
    if (argc != 9)
    {
        printf("missing parameter\n");
        return 0;
    }
    t_args *args = malloc(sizeof(t_args));
    memset((void*)args, 0, sizeof(t_args)); // pode ser usado e eh bom inicializar a memoria limpa.

    // seria bom rodar um loop e tentar dar atoi, se falhar ja da erro, de 1 a 7, a ultima eh apenas string
    // temos que gerenciar o erro de conversao, o interessante eh que atoi retorna 0 se der erro, porem as vezes queremos 0
    // acho que podemos usar o strcmp() para saber se o argumento recebido realmente foi 0
    // isso vai de acordo com as regras, rejeitar 1) negativos, 2) nao inteiros, 3 scheduler nao fifo/edf
    args->number_of_coders = atoi(argv[1]);
    args->time_to_burnout = atoi(argv[2]);
    args->time_to_compile = atoi(argv[3]);
    args->time_to_debug = atoi(argv[4]);
    args->time_to_refactor = atoi(argv[5]);
    args->number_of_compiles_required = atoi(argv[6]);
    args->dongle_cooldown = atoi(argv[7]);
    args->scheduler = argv[8];

    // essas regras abaixo tambem eh bom refatorar.
    if (strcmp(args->scheduler, "edf") && strcmp(args->scheduler, "fifo"))
    {
        printf("invalid scheduler\n");
        return 0;
    }
    if (args->number_of_coders < 1)
    {
        printf("not enough coders\n");
        return 0;
    }
    return 0;
}
