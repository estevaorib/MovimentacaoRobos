#include "robo.h"
#include "corredor.h"
#include "registro.h"

void criarRobo(Robo *robo, int id_robo, Corredor *corredor)
{
    /* inicializacao semente */

    // flag para a leitura da seed que vai ser definida no terminal
    static bool semente_foi_inicializada = false;

    // semente nao inicializada
    if (!semente_foi_inicializada)
    {
        const char *semente_ambiente = getenv("CORREDOR_SEMENTE");
        if (semente_ambiente != NULL &&semente_ambiente[0] != '\0')
        { // verifica se a var da semente existe no terminal e nao eh nula
            // converte a semente em string do terminal p/ int e passa ela para o seed random usar como base
            srand((unsigned int)atoi(semente_ambiente));
        }
        else
        {
            // caso a semente nao seja definida no terminal, gera uma baseada no tempo
            srand((unsigned int)time(NULL)); 
        }

        semente_foi_inicializada = true;
    }

    /* inicializacao robo */
    robo->id = id_robo;
    robo->corredor = corredor;
    robo->estado = ROBO_CRIADO;
    robo->espera_ms = aleatorioEntre(ESPERA_MIN_MS, ESPERA_MAX_MS);
    robo->travessia_ms = aleatorioEntre(TRAVESSIA_MIN_MS, TRAVESSIA_MAX_MS);

    // define como a escolha do sentido do robo sera feita
    const char *modo_sentido_robo = getenv("CORREDOR_MODO");

    
    if (modo_sentido_robo == NULL || strcmp(modo_sentido_robo, "aleatorio") == 0){ // sem definicao da variavel ou modo aleatorio
        robo->sentido = (aleatorioEntre(0,1) == 0) ? SENTIDO_A_B : SENTIDO_B_A;
    } else if (strcmp(modo_sentido_robo, "so-ab") == 0){
        robo->sentido = SENTIDO_A_B;
    } else if (strcmp(modo_sentido_robo, "so-ba") == 0){
        robo->sentido =     SENTIDO_B_A;
    } else if (strcmp(modo_sentido_robo, "alternado") == 0){
        robo->sentido = (id_robo % 2 == 1) ? SENTIDO_A_B : SENTIDO_B_A;
    } else if (strcmp (modo_sentido_robo, "um-contra-todos") == 0){
        robo->sentido = (id_robo == 1) ? SENTIDO_B_A : SENTIDO_A_B;
    } else { // default = aleatorio
        robo->sentido = (aleatorioEntre(0, 1) == 0) ? SENTIDO_A_B : SENTIDO_B_A;
    }

}
void * rotinaRobo(void *arg){
    // void *arg == endereço da struct robo da thread
    
    // cast de void * -> Robo *
    Robo *robo = (Robo *) arg;

    // rotina robo
    aguardarEntrada(robo);
    solicitarAcesso(robo);
    entrarCorredor(robo);
    moverRobo(robo);
    sairCorredor(robo);
    liberarAcesso(robo);
    finalizarRobo(robo);

    return NULL;
}

void aguardarEntrada(Robo *robo){
    robo->estado = ROBO_AGUARDANDO_TEMPO;
    dormirMs(robo->espera_ms);
}

void moverRobo(Robo *robo){
    robo->estado = ROBO_NO_CORREDOR;
    // tempo de travessia pelo corredor
    dormirMs(robo->travessia_ms);
}
void finalizarRobo(Robo *robo){
    robo->estado = ROBO_FINALIZADO;
    logEvento("[ROBO %02d] Finalizado\n", robo->id);
    pthread_exit(NULL);
}