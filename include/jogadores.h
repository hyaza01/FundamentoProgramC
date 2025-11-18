#ifndef JOGADORES_H
#define JOGADORES_H

#include "personagem.h"

#define MAX_JOGADORES 4

typedef struct {
	Personagem jogadores[MAX_JOGADORES];
	int quantidade;
} GrupoJogadores;

void grupo_inicializar(GrupoJogadores *grupo);
Personagem *grupo_obter_jogador(GrupoJogadores *grupo, int indice);
const Personagem *grupo_obter_const(const GrupoJogadores *grupo, int indice);
int grupo_adicionar_jogador(GrupoJogadores *grupo, const Personagem *jogador);
int grupo_jogadores_vivos(const GrupoJogadores *grupo);
void grupo_exibir(const GrupoJogadores *grupo);
int grupo_salvar(const GrupoJogadores *grupo, const char *caminho);
int grupo_carregar(GrupoJogadores *grupo, const char *caminho);

#endif /* JOGADORES_H */
