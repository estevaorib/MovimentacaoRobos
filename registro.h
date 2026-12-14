#ifndef REGISTRO_H
#define REGISTRO_H

#include "common.h"

/* inicializa e destroi o mutex interno do log */
void iniciarLog(void);
void encerrarLog(void);

/* wrapper thread-safe pro vprintf com fflush pra nao quebrar a saida */
void logEvento(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));

/* registra entrada e saida do corredor usando o mutex do corredor */
void entrarCorredor(Robo *r);
void sairCorredor(Robo *r);

/* mostra um resumo do estado atual do corredor */
void exibirEstado(Corredor *c);

/* confere se as regras do corredor estao certinhas, retorna 1 se ok e 0 se deu ruim */
int verificarInvariantes(Corredor *c);

#endif /* registro_h */