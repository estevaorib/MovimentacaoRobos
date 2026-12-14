#ifndef ROBO_H
#define ROBO_H

#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

void criarRobo(Robo *robo, int id_robo, Corredor *corredor);
void *rotinaRobo(void *arg);
void aguardarEntrada(Robo *robo);
void moverRobo(Robo *robo);
void finalizarRobo(Robo *robo);

#endif