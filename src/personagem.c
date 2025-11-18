// Implementacao das rotinas de personagem para o sistema multiplayer.

#include <stdio.h>
#include <string.h>

#include "../include/personagem.h"

static const char *ARTE_GUERREIRO[] = {
    "      /^\\",
    "  ___/___\\___",
    "    ( 0 0 )",
    "    |  ^  |",
    "    | === |",
    "   /|  |  |\\",
    "  /_|__|__|_\\"
};

static const char *ARTE_MAGO[] = {
    "      /\\",
    "     /__\\",
    "    /\\  /\\",
    "     ||||",
    "     ||||",
    "    /____\\",
    "      ||",
    "     /__\\"
};

static const char *ARTE_ARQUEIRO[] = {
    "     /\\",
    "    /__\\",
    "     ||",
    "<=== ||---->",
    "     ||",
    "    /  \\",
    "   /____\\"
};

static const char *ARTE_CURANDEIRO[] = {
    "     .-.",
    "    /___\\",
    "    | + |",
    "    | | |",
    "   /|_|_|\\",
    "     / \\",
    "    /   \\",
};

static int clamp(int valor, int minimo, int maximo) {
    if (valor < minimo) {
        return minimo;
    }
    if (valor > maximo) {
        return maximo;
    }
    return valor;
}

static int calcularExperienciaMeta(int nivel) {
    return 100 + (nivel - 1) * 75;
}

static void definirAtributosPorClasse(Personagem *p, ClasseTipo classe) {
    switch (classe) {
        case CLASSE_GUERREIRO:
            p->atributos[ATR_STR] = 16;
            p->atributos[ATR_AGI] = 11;
            p->atributos[ATR_CON] = 15;
            p->atributos[ATR_INT] = 9;
            p->atributos[ATR_LCK] = 10;
            p->defesaBase = 14;
            p->esquivaBase = 10;
            break;
        case CLASSE_MAGO:
            p->atributos[ATR_STR] = 9;
            p->atributos[ATR_AGI] = 12;
            p->atributos[ATR_CON] = 11;
            p->atributos[ATR_INT] = 16;
            p->atributos[ATR_LCK] = 12;
            p->defesaBase = 10;
            p->esquivaBase = 12;
            break;
        case CLASSE_ARQUEIRO:
            p->atributos[ATR_STR] = 12;
            p->atributos[ATR_AGI] = 16;
            p->atributos[ATR_CON] = 12;
            p->atributos[ATR_INT] = 11;
            p->atributos[ATR_LCK] = 13;
            p->defesaBase = 11;
            p->esquivaBase = 14;
            break;
        case CLASSE_CURANDEIRO:
        default:
            p->atributos[ATR_STR] = 10;
            p->atributos[ATR_AGI] = 11;
            p->atributos[ATR_CON] = 14;
            p->atributos[ATR_INT] = 15;
            p->atributos[ATR_LCK] = 12;
            p->defesaBase = 12;
            p->esquivaBase = 11;
            break;
    }
}

static void atualizarVidaMaxima(Personagem *p) {
    int bonusCon = personagem_modificador(p, ATR_CON);
    p->vidaMaxima = 28 + (p->nivel * 6) + (bonusCon * 2);
    if (p->vidaMaxima < 10) {
        p->vidaMaxima = 10;
    }
    if (p->vidaAtual > p->vidaMaxima) {
        p->vidaAtual = p->vidaMaxima;
    }
}

static void resetarCooldowns(Personagem *p) {
    for (int i = 0; i < HAB_TOTAL; ++i) {
        p->cooldowns[i] = 0;
    }
}

static void imprimirArte(const char *linhas[], int total) {
    if (!linhas || total <= 0) {
        return;
    }
    for (int i = 0; i < total; ++i) {
        puts(linhas[i]);
    }
}

void personagem_inicializar(Personagem *p, const char *nome, ClasseTipo classe) {
    if (!p) {
        return;
    }
    memset(p, 0, sizeof(Personagem));
    if (nome) {
        strncpy(p->nome, nome, MAX_NOME - 1);
        p->nome[MAX_NOME - 1] = '\0';
    } else {
        strncpy(p->nome, "Aventureiro", MAX_NOME - 1);
    }
    p->classe = classe;
    p->vivo = 1;
    p->nivel = 1;
    p->experiencia = 0;
    p->experienciaProximoNivel = calcularExperienciaMeta(p->nivel);
    definirAtributosPorClasse(p, classe);
    p->buffEsquivaTurnos = 0;
    p->buffSorteTurnos = 0;
    p->bonusEsquiva = 0;
    p->bonusSorte = 0;
    p->buffAtaqueTurnos = 0;
    p->bonusAtaque = 0;
    p->escudoTemporario = 0;
    p->inventarioPocoes = 1;
    resetarCooldowns(p);
    atualizarVidaMaxima(p);
    p->vidaAtual = p->vidaMaxima;
}

int personagem_modificador(const Personagem *p, TipoAtributo atributo) {
    if (!p || atributo < 0 || atributo >= ATR_TOTAL) {
        return 0;
    }
    int valor = p->atributos[atributo];
    return (valor - 10) / 2;
}

void personagem_aplicar_dano(Personagem *p, int dano) {
    if (!p || dano <= 0) {
        return;
    }
    if (p->escudoTemporario > 0) {
        int absorvido = dano < p->escudoTemporario ? dano : p->escudoTemporario;
        p->escudoTemporario -= absorvido;
        dano -= absorvido;
        if (absorvido > 0) {
            printf("O escudo de %s absorve %d de dano!\n", p->nome, absorvido);
        }
    }
    if (dano <= 0) {
        return;
    }
    p->vidaAtual -= dano;
    if (p->vidaAtual <= 0) {
        p->vidaAtual = 0;
        p->vivo = 0;
    }
}

void personagem_curar(Personagem *p, int quantidade) {
    if (!p || quantidade <= 0) {
        return;
    }
    p->vidaAtual += quantidade;
    if (p->vidaAtual > p->vidaMaxima) {
        p->vidaAtual = p->vidaMaxima;
    }
    if (p->vidaAtual > 0) {
        p->vivo = 1;
    }
}

void personagem_ganhar_xp(Personagem *p, int xp) {
    if (!p || xp <= 0) {
        return;
    }
    p->experiencia += xp;
    while (p->experiencia >= p->experienciaProximoNivel) {
        p->experiencia -= p->experienciaProximoNivel;
        p->nivel += 1;
        for (int i = 0; i < ATR_TOTAL; ++i) {
            if (i == ATR_STR || i == ATR_CON) {
                p->atributos[i] += 1;
            } else if (i == ATR_INT && p->classe == CLASSE_MAGO) {
                p->atributos[i] += 1;
            } else if (i == ATR_AGI && p->classe == CLASSE_ARQUEIRO) {
                p->atributos[i] += 1;
            }
        }
        p->defesaBase += 1;
        p->esquivaBase += 1;
        atualizarVidaMaxima(p);
        p->vidaAtual = p->vidaMaxima;
        p->vivo = 1;
        p->experienciaProximoNivel = calcularExperienciaMeta(p->nivel);
        printf("%s alcancou o nivel %d!\n", p->nome, p->nivel);
    }
}

void personagem_reduzir_cooldowns(Personagem *p) {
    if (!p) {
        return;
    }
    for (int i = 0; i < HAB_TOTAL; ++i) {
        if (p->cooldowns[i] > 0) {
            p->cooldowns[i] -= 1;
        }
    }
}

int personagem_habilidade_pronta(const Personagem *p, TipoHabilidade habilidade) {
    if (!p || habilidade < 0 || habilidade >= HAB_TOTAL) {
        return 0;
    }
    return p->cooldowns[habilidade] == 0;
}

void personagem_colocar_cooldown(Personagem *p, TipoHabilidade habilidade, int valor) {
    if (!p || habilidade < 0 || habilidade >= HAB_TOTAL) {
        return;
    }
    p->cooldowns[habilidade] = clamp(valor, 0, 10);
}

void personagem_atualizar_buffs(Personagem *p) {
    if (!p) {
        return;
    }
    if (p->buffEsquivaTurnos > 0) {
        p->buffEsquivaTurnos -= 1;
        if (p->buffEsquivaTurnos == 0) {
            p->bonusEsquiva = 0;
        }
    }
    if (p->buffSorteTurnos > 0) {
        p->buffSorteTurnos -= 1;
        if (p->buffSorteTurnos == 0) {
            p->bonusSorte = 0;
        }
    }
    if (p->buffAtaqueTurnos > 0) {
        p->buffAtaqueTurnos -= 1;
        if (p->buffAtaqueTurnos == 0) {
            p->bonusAtaque = 0;
        }
    }
}

int personagem_usar_pocao(Personagem *p) {
    if (!p || p->inventarioPocoes <= 0) {
        return 0;
    }
    int cura = 10 + personagem_modificador(p, ATR_CON);
    if (cura < 6) {
        cura = 6;
    }
    personagem_curar(p, cura);
    p->inventarioPocoes -= 1;
    return cura;
}

int personagem_esta_vivo(const Personagem *p) {
    return p && p->vivo && p->vidaAtual > 0;
}

const char *personagem_nome_classe(ClasseTipo classe) {
    switch (classe) {
        case CLASSE_GUERREIRO: return "Guerreiro";
        case CLASSE_MAGO: return "Mago";
        case CLASSE_ARQUEIRO: return "Arqueiro";
        case CLASSE_CURANDEIRO: return "Curandeiro";
        default: return "Aventureiro";
    }
}

void personagem_imprimir_barra(const char *rotulo, int atual, int maximo, int largura) {
    if (largura <= 0) {
        largura = 20;
    }
    if (maximo <= 0) {
        maximo = 1;
    }
    if (atual < 0) {
        atual = 0;
    }
    if (atual > maximo) {
        atual = maximo;
    }
    int preenchidos = (atual * largura + maximo - 1) / maximo;
    if (preenchidos < 0) {
        preenchidos = 0;
    }
    if (preenchidos > largura) {
        preenchidos = largura;
    }
    printf("%-10s [", rotulo ? rotulo : "Status");
    for (int i = 0; i < largura; ++i) {
        putchar(i < preenchidos ? '#' : '-');
    }
    printf("] %d/%d\n", atual, maximo);
}

void personagem_exibir_arte(const Personagem *p) {
    if (!p) {
        return;
    }
    switch (p->classe) {
        case CLASSE_GUERREIRO:
            imprimirArte(ARTE_GUERREIRO, (int)(sizeof(ARTE_GUERREIRO) / sizeof(ARTE_GUERREIRO[0])));
            break;
        case CLASSE_MAGO:
            imprimirArte(ARTE_MAGO, (int)(sizeof(ARTE_MAGO) / sizeof(ARTE_MAGO[0])));
            break;
        case CLASSE_ARQUEIRO:
            imprimirArte(ARTE_ARQUEIRO, (int)(sizeof(ARTE_ARQUEIRO) / sizeof(ARTE_ARQUEIRO[0])));
            break;
        case CLASSE_CURANDEIRO:
        default:
            imprimirArte(ARTE_CURANDEIRO, (int)(sizeof(ARTE_CURANDEIRO) / sizeof(ARTE_CURANDEIRO[0])));
            break;
    }
}

void personagem_exibir(const Personagem *p) {
    if (!p) {
        return;
    }
    printf("\n=== Status do Personagem ===\n");
    personagem_exibir_arte(p);
    printf("Nome: %s | Classe: %s\n", p->nome, personagem_nome_classe(p->classe));
    printf("Nivel: %d (XP %d/%d)\n", p->nivel, p->experiencia, p->experienciaProximoNivel);
    personagem_imprimir_barra("Vida", p->vidaAtual, p->vidaMaxima, 30);
    printf("Pocoes: %d\n", p->inventarioPocoes);
    if (p->escudoTemporario > 0) {
        printf("Escudo ativo: %d\n", p->escudoTemporario);
    }
    if (p->bonusAtaque > 0) {
        printf("Impulso ofensivo: +%d para ataques (%d turno%s)\n",
               p->bonusAtaque,
               p->buffAtaqueTurnos,
               p->buffAtaqueTurnos == 1 ? "" : "s");
    }
    printf("Defesa base: %d | Esquiva base: %d\n", p->defesaBase, p->esquivaBase);
    printf("STR: %d | AGI: %d | CON: %d | INT: %d | LCK: %d\n",
           p->atributos[ATR_STR],
           p->atributos[ATR_AGI],
           p->atributos[ATR_CON],
           p->atributos[ATR_INT],
           p->atributos[ATR_LCK]);
    printf("Cooldowns principais:\n");
    switch (p->classe) {
        case CLASSE_GUERREIRO:
            printf("  Golpe Titanico: %d | Grito de Guerra: %d\n",
                   p->cooldowns[HAB_GUERREIRO_GOLPE_TITANICO],
                   p->cooldowns[HAB_GUERREIRO_GRITO_GUERRA]);
            break;
        case CLASSE_MAGO:
            printf("  Chamas Antigas: %d | Barreira Arcana: %d\n",
                   p->cooldowns[HAB_MAGO_CHAMAS_ANTIGAS],
                   p->cooldowns[HAB_MAGO_BARREIRA_ARCANA]);
            break;
        case CLASSE_ARQUEIRO:
            printf("  Chuva de Flechas: %d | Tiro Preciso: %d\n",
                   p->cooldowns[HAB_ARQUEIRO_CHUVA_FLECHAS],
                   p->cooldowns[HAB_ARQUEIRO_TIRO_PRECISO]);
            break;
        case CLASSE_CURANDEIRO:
        default:
            printf("  Luz Regeneradora: %d | Escudo Divino: %d\n",
                   p->cooldowns[HAB_CURANDEIRO_LUZ_REGENERADORA],
                   p->cooldowns[HAB_CURANDEIRO_ESCUDO_DIVINO]);
            break;
    }
}


