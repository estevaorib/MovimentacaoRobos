#define _POSIX_C_SOURCE 200809L

#include "common.h"

#include <errno.h>
#include <stdlib.h>
#include <time.h>

static _Thread_local unsigned int semente_thread;
static _Thread_local int semente_pronta = 0;

int aleatorioEntre(int min, int max) {
    if (!semente_pronta) {
        semente_thread = (unsigned int)rand();
        semente_pronta = 1;
    }
    if (max <= min) {
        return min;
    }
    return min + rand_r(&semente_thread) % (max - min + 1);
}

void dormirMs(int ms) {
    struct timespec pedido;
    struct timespec restante;

    if (ms <= 0) {
        return;
    }
    pedido.tv_sec = ms / 1000;
    pedido.tv_nsec = (long)(ms % 1000) * 1000000L;

    while (nanosleep(&pedido, &restante) == -1 && errno == EINTR) {
        pedido = restante;
    }
}

const char *nomeSentido(Sentido s) {
    switch (s) {
    case SENTIDO_A_B:
        return "A -> B";
    case SENTIDO_B_A:
        return "B -> A";
    default:
        return "NENHUM";
    }
}

Sentido sentidoOposto(Sentido s) {
    switch (s) {
    case SENTIDO_A_B:
        return SENTIDO_B_A;
    case SENTIDO_B_A:
        return SENTIDO_A_B;
    default:
        return SENTIDO_NENHUM;
    }
}
