#ifndef COMBATE_H
#define COMBATE_H

#include "personagem.h"
#include "jogadores.h"

typedef struct {
    char nome[48];
    int vida;
    int vidaMaxima;
    int defesa;
    int esquiva;
    int ataqueBonus;
    int dadoDano;
    int facesDano;
    int recompensaXP;
} Inimigo;

void combate_iniciar(GrupoJogadores *grupo);

#endif /* COMBATE_H */


