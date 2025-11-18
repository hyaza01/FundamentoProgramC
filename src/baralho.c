// Tabela de habilidades especiais do sistema.

#include <stdio.h>

#include "../include/baralho.h"

static const DefinicaoHabilidade HABILIDADES[HAB_TOTAL] = {
    {
        HAB_GUERREIRO_GOLPE_TITANICO,
        CLASSE_GUERREIRO,
        "Golpe Titanico",
        "Esmaga o inimigo com a forca de um ariete, causando dano massivo e podendo atordoar.",
        3
    },
    {
        HAB_GUERREIRO_GRITO_GUERRA,
        CLASSE_GUERREIRO,
        "Grito de Guerra",
        "Reune os aliados, concedendo bonus ofensivos e reflexos mais rapidos por alguns turnos.",
        4
    },
    {
        HAB_GUERREIRO_IMPACTO_SISMICO,
        CLASSE_GUERREIRO,
        "Impacto Sismico",
        "Golpe certeiro que ignora a defesa inimiga e provoca ondas de choque.",
        5
    },
    {
        HAB_MAGO_CHAMAS_ANTIGAS,
        CLASSE_MAGO,
        "Chamas Antigas",
        "Projeta fogo ancestral que continua queimando o alvo apos o impacto.",
        3
    },
    {
        HAB_MAGO_BARREIRA_ARCANA,
        CLASSE_MAGO,
        "Barreira Arcana",
        "Invoca um manto protetor que absorve dano para todo o grupo.",
        4
    },
    {
        HAB_MAGO_TEMPESTADE_ARCANA,
        CLASSE_MAGO,
        "Tempestade Arcana",
        "Convoca raios e ventos cortantes que drenam a vigor do chefe.",
        5
    },
    {
        HAB_ARQUEIRO_CHUVA_FLECHAS,
        CLASSE_ARQUEIRO,
        "Chuva de Flechas",
        "Dispara uma saraivada que ignora parte da defesa inimiga.",
        3
    },
    {
        HAB_ARQUEIRO_TIRO_PRECISO,
        CLASSE_ARQUEIRO,
        "Tiro Preciso",
        "Concentra toda a atencao para um disparo certeiro que atravessa armaduras.",
        2
    },
    {
        HAB_ARQUEIRO_REDE_IMOBILIZANTE,
        CLASSE_ARQUEIRO,
        "Rede Imobilizante",
        "Uma rede de fibra lunar que aprisiona o adversario e atrasa seus ataques.",
        4
    },
    {
        HAB_CURANDEIRO_LUZ_REGENERADORA,
        CLASSE_CURANDEIRO,
        "Luz Regeneradora",
        "Banho de luz que cura e anima todos os aliados vivos.",
        3
    },
    {
        HAB_CURANDEIRO_ESCUDO_DIVINO,
        CLASSE_CURANDEIRO,
        "Escudo Divino",
        "Cria um bastiao sagrado ao redor do aliado mais ferido, absorvendo ataques futuros.",
        4
    },
    {
        HAB_CURANDEIRO_CANCAO_RENOVADORA,
        CLASSE_CURANDEIRO,
        "Cancao Renovadora",
        "Melodia que cura cada aliado e reduz recargas de habilidades.",
        5
    }
};

const DefinicaoHabilidade *habilidade_obter(TipoHabilidade tipo) {
    if (tipo < 0 || tipo >= HAB_TOTAL) {
        return NULL;
    }
    return &HABILIDADES[tipo];
}

int habilidade_recarga(TipoHabilidade tipo) {
    const DefinicaoHabilidade *def = habilidade_obter(tipo);
    return def ? def->recarga : 0;
}

int habilidade_listarDisponiveis(const Personagem *p, TipoHabilidade *destino, int capacidade) {
    if (!p || !destino || capacidade <= 0) {
        return 0;
    }
    int quantidade = 0;
    puts("\n== Habilidades ==");
    for (int i = 0; i < HAB_TOTAL && quantidade < capacidade; ++i) {
        const DefinicaoHabilidade *def = habilidade_obter(i);
        if (!def || def->classe != p->classe) {
            continue;
        }
        destino[quantidade] = def->tipo;
        printf("%d) %s [CD atual: %d]\n",
               quantidade + 1,
               def->nome,
               p->cooldowns[def->tipo]);
        printf("    %s\n", def->descricao);
        ++quantidade;
    }
    if (quantidade == 0) {
        puts("Esta classe ainda nao possui habilidades especiais.");
    }
    return quantidade;
}


