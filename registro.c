#include "registro.h"

#include <stdarg.h>
#include <stdio.h>

/* mutex privado so daqui do registro.c
 * ordem fixa das travas: primeiro mutex do corredor, depois mutex_log
 * logevento nunca pode encostar no mutex do corredor pra nao dar deadlock */
static pthread_mutex_t mutex_log;

void iniciarLog(void) {
    pthread_mutex_init(&mutex_log, NULL);
}

void encerrarLog(void) {
    pthread_mutex_destroy(&mutex_log);
}

void logEvento(const char *fmt, ...) {
    va_list args;

    pthread_mutex_lock(&mutex_log);
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    fflush(stdout); /* garante que sai tudo certinho mesmo jogando pra arquivo */
    pthread_mutex_unlock(&mutex_log);
}

void entrarCorredor(Robo *r) {
    Corredor *c = r->corredor;

    r->estado = ROBO_NO_CORREDOR;

    pthread_mutex_lock(&c->mutex);

    /* atualiza o pico de robos dentro, robos_dentro ja veio incrementado de outro modulo */
    if (c->robos_dentro > c->max_simultaneos) {
        c->max_simultaneos = c->robos_dentro;
    }

    if (r->sentido == SENTIDO_A_B || r->sentido == SENTIDO_B_A) {
        c->total_travessias[r->sentido]++;
    }

    /* loga ainda dentro da secao critica pra manter a ordem real no arquivo */
    logEvento("[ROBO %02d] Entrou no corredor - %s\n",
              r->id, nomeSentido(r->sentido));

    pthread_mutex_unlock(&c->mutex);
}

void sairCorredor(Robo *r) {
    Corredor *c = r->corredor;

    pthread_mutex_lock(&c->mutex);

    c->robos_dentro--;
    /* nao dar sem_post nem signal aqui, isso fica pro outro modulo */
    logEvento("[ROBO %02d] Saiu do corredor\n", r->id);

    pthread_mutex_unlock(&c->mutex);
}

void exibirEstado(Corredor *c) {
    const char *sentido_str;

    pthread_mutex_lock(&c->mutex);

    if (c->sentido_atual == SENTIDO_A_B || c->sentido_atual == SENTIDO_B_A) {
        sentido_str = nomeSentido(c->sentido_atual);
    } else {
        sentido_str = "NENHUM (livre)";
    }

    logEvento("[ESTADO] Sentido: %s | Dentro: %d/%d | Esperando A->B: %d, B->A: %d | "
              "Lote: %d | Travessias A->B: %d, B->A: %d | Pico: %d\n",
              sentido_str,
              c->robos_dentro,
              CAPACIDADE_CORREDOR,
              c->esperando[SENTIDO_A_B],
              c->esperando[SENTIDO_B_A],
              c->consecutivos,
              c->total_travessias[SENTIDO_A_B],
              c->total_travessias[SENTIDO_B_A],
              c->max_simultaneos);

    pthread_mutex_unlock(&c->mutex);
}

int verificarInvariantes(Corredor *c) {
    int valido = 1;

    pthread_mutex_lock(&c->mutex);

    /* nao pode ter robo negativo nem passar da capacidade */
    if (c->robos_dentro < 0 || c->robos_dentro > CAPACIDADE_CORREDOR) {
        valido = 0;
    }

    /* fila de espera tambem nao pode ficar negativa */
    if (c->esperando[SENTIDO_A_B] < 0 || c->esperando[SENTIDO_B_A] < 0) {
        valido = 0;
    }

    /* se tem gente dentro, tem que ter um sentido valido definido */
    if (c->robos_dentro > 0 &&
        c->sentido_atual != SENTIDO_A_B &&
        c->sentido_atual != SENTIDO_B_A) {
        valido = 0;
    }

    pthread_mutex_unlock(&c->mutex);

    return valido;
}