#ifndef COMMON_H
#define COMMON_H

#include <pthread.h>
#include <semaphore.h>

#define CAPACIDADE_CORREDOR 3

#ifndef LIMITE_CONSECUTIVOS
#define LIMITE_CONSECUTIVOS 3
#endif

#ifndef ESPERA_MIN_MS
#define ESPERA_MIN_MS 10
#endif

#ifndef ESPERA_MAX_MS
#define ESPERA_MAX_MS 200
#endif

#ifndef TRAVESSIA_MIN_MS
#define TRAVESSIA_MIN_MS 10
#endif

#ifndef TRAVESSIA_MAX_MS
#define TRAVESSIA_MAX_MS 100
#endif

typedef enum {
    SENTIDO_NENHUM = -1,
    SENTIDO_A_B = 0,
    SENTIDO_B_A = 1
} Sentido;

typedef enum {
    ROBO_CRIADO,
    ROBO_AGUARDANDO_TEMPO,
    ROBO_AGUARDANDO_AUTORIZACAO,
    ROBO_NO_CORREDOR,
    ROBO_FINALIZADO
} EstadoRobo;

typedef struct {
    pthread_mutex_t mutex;          /* trava pra proteger tudo aqui embaixo */
    pthread_cond_t cond_sentido[2]; /* uma cond pra cada sentido: a->b e b->a */
    sem_t vagas;                    /* comeca valendo a capacidade do corredor */
    Sentido sentido_atual;          /* fica nenhum quando o corredor ta livre */
    int robos_dentro;
    int esperando[2];               /* quantos tao na fila esperando, por sentido */
    int consecutivos;               /* quantos ja passaram seguidos no mesmo sentido */
    int total_travessias[2];        /* total que ja atravessou em cada sentido */
    int max_simultaneos;            /* pico maximo de robos la dentro ao mesmo tempo */
} Corredor;

typedef struct {
    int id;                         /* id unico de 1 ate n */
    Sentido sentido;                /* sorteado no criarrobo */
    EstadoRobo estado;
    int espera_ms;                  /* sorteado no criarrobo */
    int travessia_ms;               /* sorteado no criarrobo */
    pthread_t thread;
    Corredor *corredor;             /* ponteiro pro corredor compartilhado */
} Robo;

/* funcoes do utils.h */
int aleatorioEntre(int min, int max); /* thread-safe usando rand_r */
void dormirMs(int ms);
const char *nomeSentido(Sentido s);   /* devolve "A -> B" ou "B -> A" */
Sentido sentidoOposto(Sentido s);

/* funcoes basicas do registro.h */
void iniciarLog(void);
void encerrarLog(void);
void logEvento(const char *fmt, ...); // protegido por mutex proprio

#endif /* common_h */