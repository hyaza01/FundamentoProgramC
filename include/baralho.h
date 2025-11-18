#ifndef HABILIDADES_H
#define HABILIDADES_H

#include "personagem.h"

typedef struct {
    TipoHabilidade tipo;
    ClasseTipo classe;
    const char *nome;
    const char *descricao;
    int recarga;
} DefinicaoHabilidade;

const DefinicaoHabilidade *habilidade_obter(TipoHabilidade tipo);
int habilidade_recarga(TipoHabilidade tipo);
int habilidade_listarDisponiveis(const Personagem *p, TipoHabilidade *destino, int capacidade);

#endif /* HABILIDADES_H */


