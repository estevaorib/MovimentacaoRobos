#ifndef CORREDOR_H
#define CORREDOR_H

#include "common.h"

void inicializarCorredor(Corredor *c);

void destruirCorredor(Corredor *c);

void solicitarAcesso(Robo *r);

void liberarAcesso(Robo *r);

#endif
