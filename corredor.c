#include "corredor.h"
#include "registro.h"

void inicializarCorredor(Corredor *c){
    pthread_mutex_init(&c->mutex, NULL);
    pthread_cond_init(&c->cond_sentido[SENTIDO_A_B], NULL);
    pthread_cond_init(&c->cond_sentido[SENTIDO_B_A], NULL);
    sem_init(&c->vagas, 0, CAPACIDADE_CORREDOR);

    c->sentido_atual = SENTIDO_NENHUM;
    c->robos_dentro = 0;
    c->esperando[SENTIDO_A_B] = 0;
    c->esperando[SENTIDO_B_A] = 0;
    c->consecutivos = 0;
    c->total_travessias[SENTIDO_A_B] = 0;
    c->total_travessias[SENTIDO_B_A] = 0;
    c->max_simultaneos = 0;
}

void destruirCorredor(Corredor *c){
    pthread_mutex_destroy(&c->mutex);
    pthread_cond_destroy(&c->cond_sentido[SENTIDO_A_B]);
    pthread_cond_destroy(&c->cond_sentido[SENTIDO_B_A]);
    sem_destroy(&c->vagas);
}

static int direcaoPermitida(Corredor *c, Sentido d){
    if(c->sentido_atual == SENTIDO_NENHUM){
        return 1;
    }
    if(c->sentido_atual != d){
        return 0;
    }
    if(c->esperando[sentidoOposto(d)] > 0 && c->consecutivos >= LIMITE_CONSECUTIVOS){
        return 0;
    }
    return 1;
}

void solicitarAcesso(Robo *r){
    Corredor *c = r->corredor;
    const Sentido d = r->sentido;

    pthread_mutex_lock(&c->mutex);

    r->estado = ROBO_AGUARDANDO_AUTORIZACAO;
    c->esperando[d]++;
    logEvento("[ROBO %02d] Aguardando autorização - %s\n", r->id, nomeSentido(d));

    while(!direcaoPermitida(c, d) || sem_trywait(&c->vagas) != 0){
        pthread_cond_wait(&c->cond_sentido[d], &c->mutex);
    }

    c->esperando[d]--;
    c->robos_dentro++;
    if(c->sentido_atual != d){
        c->sentido_atual = d;
        c->consecutivos = 0;
    }
    c->consecutivos++;

    pthread_mutex_unlock(&c->mutex);
}

void liberarAcesso(Robo *r){
    Corredor *c = r->corredor;
    const Sentido oposto = sentidoOposto(r->sentido);

    pthread_mutex_lock(&c->mutex);

    sem_post(&c->vagas);

    if(c->robos_dentro == 0){
        logEvento("[SISTEMA] Corredor liberado\n");
        if(c->esperando[oposto] > 0){
            c->sentido_atual = oposto;
            c->consecutivos = 0;
            pthread_cond_broadcast(&c->cond_sentido[oposto]);
        }
        else{
            c->sentido_atual = SENTIDO_NENHUM;
            c->consecutivos = 0;
            pthread_cond_broadcast(&c->cond_sentido[r->sentido]);
        }
    }
    else{
        pthread_cond_signal(&c->cond_sentido[c->sentido_atual]);
    }

    pthread_mutex_unlock(&c->mutex);
}
