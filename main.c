#include "common.h"
#include "corredor.h"
#include "registro.h"
#include "robo.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROBOS 1024

/* valida argv[1]: inteiro de 1 a MAX_ROBOS, sem nada sobrando depois do numero.
 * devolve a quantidade de robos ou -1 se for invalido */
int lerArgumentos(int argc, char **argv) {
    char *fim;
    long n;

    if (argc != 2) {
        fprintf(stderr, "uso: %s <quantidade de robos (1 a %d)>\n",
                argc > 0 ? argv[0] : "corredor", MAX_ROBOS);
        return -1;
    }

    errno = 0;
    n = strtol(argv[1], &fim, 10);
    if (errno != 0 || fim == argv[1] || *fim != '\0' || n < 1 || n > MAX_ROBOS) {
        fprintf(stderr, "erro: quantidade invalida '%s' (use um inteiro de 1 a %d)\n",
                argv[1], MAX_ROBOS);
        return -1;
    }
    return (int)n;
}

static void exibirBanner(void) {
    logEvento("SISTEMA DE CONTROLE DO CORREDOR\n");
}

//cria os robos e suas threads//
static int criarThreads(Robo *robos, int n, Corredor *c) {
    int i;

    for (i = 0; i < n; i++) {
        criarRobo(&robos[i], i + 1, c);
        if (pthread_create(&robos[i].thread, NULL, rotinaRobo, &robos[i]) != 0) {
            logEvento("[SISTEMA] Erro ao criar a thread do robo %02d\n", i + 1);
            break;
        }
    }
    return i;
}

static void aguardarThreads(Robo *robos, int n) {
    int i;

    for (i = 0; i < n; i++) {
        pthread_join(robos[i].thread, NULL);
    }
}

static void exibirResumo(Corredor *c, int finalizados) {
    logEvento("RESUMO FINAL\n");
    exibirEstado(c);
    logEvento("[SISTEMA] Invariantes: %s\n",
              verificarInvariantes(c) ? "OK" : "VIOLADAS");
    logEvento("[SISTEMA] Finalizados: %d\n", finalizados);
}

int main(int argc, char **argv) {
    Corredor corredor;
    Robo *robos;
    int n;
    int criados;

    n = lerArgumentos(argc, argv);
    if (n < 0) {
        return 1;
    }

    robos = calloc((size_t)n, sizeof(Robo));
    if (robos == NULL) {
        fprintf(stderr, "erro: sem memoria para %d robos\n", n);
        return 1;
    }

    iniciarLog();
    inicializarCorredor(&corredor);
    exibirBanner();

    criados = criarThreads(robos, n, &corredor);
    aguardarThreads(robos, criados);
    exibirResumo(&corredor, criados);

    free(robos);
    destruirCorredor(&corredor);
    encerrarLog();

    return criados == n ? 0 : 1;
}
