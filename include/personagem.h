#ifndef PERSONAGEM_H
#define PERSONAGEM_H

#include <stdio.h>

#define MAX_NOME 64

typedef enum {
    ATR_STR = 0,
    ATR_AGI,
    ATR_CON,
    ATR_INT,
    ATR_LCK,
    ATR_TOTAL
} TipoAtributo;

typedef enum {
    HAB_GUERREIRO_GOLPE_TITANICO = 0,
    HAB_GUERREIRO_GRITO_GUERRA,
    HAB_GUERREIRO_IMPACTO_SISMICO,
    HAB_MAGO_CHAMAS_ANTIGAS,
    HAB_MAGO_BARREIRA_ARCANA,
    HAB_MAGO_TEMPESTADE_ARCANA,
    HAB_ARQUEIRO_CHUVA_FLECHAS,
    HAB_ARQUEIRO_TIRO_PRECISO,
    HAB_ARQUEIRO_REDE_IMOBILIZANTE,
    HAB_CURANDEIRO_LUZ_REGENERADORA,
    HAB_CURANDEIRO_ESCUDO_DIVINO,
    HAB_CURANDEIRO_CANCAO_RENOVADORA,
    HAB_TOTAL
} TipoHabilidade;

typedef enum {
    CLASSE_GUERREIRO = 0,
    CLASSE_MAGO,
    CLASSE_ARQUEIRO,
    CLASSE_CURANDEIRO,
    CLASSE_TOTAL
} ClasseTipo;

typedef struct {
    char nome[MAX_NOME];
    ClasseTipo classe;
    int vivo;
    int nivel;
    int experiencia;
    int experienciaProximoNivel;
    int vidaMaxima;
    int vidaAtual;
    int defesaBase;
    int esquivaBase;
    int atributos[ATR_TOTAL];
    int cooldowns[HAB_TOTAL];
    int buffEsquivaTurnos;
    int buffSorteTurnos;
    int bonusEsquiva;
    int bonusSorte;
    int buffAtaqueTurnos;
    int bonusAtaque;
    int escudoTemporario;
    int inventarioPocoes;
} Personagem;

void personagem_inicializar(Personagem *p, const char *nome, ClasseTipo classe);
int personagem_modificador(const Personagem *p, TipoAtributo atributo);
void personagem_aplicar_dano(Personagem *p, int dano);
void personagem_curar(Personagem *p, int quantidade);
void personagem_ganhar_xp(Personagem *p, int xp);
void personagem_reduzir_cooldowns(Personagem *p);
int personagem_habilidade_pronta(const Personagem *p, TipoHabilidade habilidade);
void personagem_colocar_cooldown(Personagem *p, TipoHabilidade habilidade, int valor);
void personagem_atualizar_buffs(Personagem *p);
void personagem_exibir(const Personagem *p);
int personagem_usar_pocao(Personagem *p);
int personagem_esta_vivo(const Personagem *p);
const char *personagem_nome_classe(ClasseTipo classe);
void personagem_imprimir_barra(const char *rotulo, int atual, int maximo, int largura);
void personagem_exibir_arte(const Personagem *p);

#endif /* PERSONAGEM_H */


