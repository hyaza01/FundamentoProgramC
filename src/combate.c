// Combate cooperativo baseado em D20 com iniciativa e turnos individuais.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/arquivos.h"
#include "../include/baralho.h"
#include "../include/combate.h"
#include "../include/jogadores.h"

#define ANSI_RESET "\x1b[0m"
#define ANSI_BOLD "\x1b[1m"
#define ANSI_RED "\x1b[31m"
#define ANSI_GREEN "\x1b[32m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_BLUE "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CYAN "\x1b[36m"
#define ANSI_BOLD_RED "\x1b[1;31m"
#define ANSI_BOLD_CYAN "\x1b[1;36m"
#define ANSI_BOLD_GREEN "\x1b[1;32m"
#define ANSI_BOLD_YELLOW "\x1b[1;33m"

static void imprimirBlocoTitulo(const char *titulo, const char *cor) {
    printf("%s============================================%s\n", cor, ANSI_RESET);
    printf("%s== %s ==%s\n", cor, titulo, ANSI_RESET);
    printf("%s============================================%s\n", cor, ANSI_RESET);
}

static void anunciarAtaqueChefe(const Inimigo *inimigo) {
    printf("\n%s>>>> %s prepara um ataque! <<<<%s\n",
           ANSI_BOLD_RED,
           inimigo->nome,
           ANSI_RESET);
}

typedef enum {
    TURNO_ATACAR = 1,
    TURNO_HABILIDADE,
    TURNO_ITEM,
    TURNO_DEFENDER,
    TURNO_TATICA
} OpcaoTurno;

typedef struct {
    int atordoadoTurnos;
    int queimandoTurnos;
    int danoQueimadura;
    int ataqueReduzidoTurnos;
    int penalidadeAtaque;
} EstadoInimigo;

static Inimigo gerarInimigo(const GrupoJogadores *grupo) {
    int vivos = grupo_jogadores_vivos(grupo);
    if (vivos <= 0) {
        vivos = 1;
    }
    int nivelMedio = 0;
    for (int i = 0; i < grupo->quantidade; ++i) {
        nivelMedio += grupo->jogadores[i].nivel;
    }
    nivelMedio = nivelMedio / vivos;
    if (nivelMedio <= 0) {
        nivelMedio = 1;
    }
    Inimigo inimigo;
    snprintf(inimigo.nome, sizeof(inimigo.nome), "Senhor das Sombras Nv.%d", nivelMedio);
    inimigo.vida = 30 + nivelMedio * 8;
    inimigo.vidaMaxima = inimigo.vida;
    inimigo.defesa = 12 + nivelMedio;
    inimigo.esquiva = 10 + nivelMedio / 2;
    inimigo.ataqueBonus = 4 + nivelMedio;
    inimigo.dadoDano = 2;
    inimigo.facesDano = 6;
    inimigo.recompensaXP = 80 + nivelMedio * 15;
    return inimigo;
}

static void exibirStatusGrupo(const GrupoJogadores *grupo,
                              const Inimigo *inimigo,
                              const EstadoInimigo *estado) {
    puts("");
    imprimirBlocoTitulo("Estado do Confronto", ANSI_BOLD_CYAN);
    printf("%sChefe:%s %s%s%s\n",
           ANSI_YELLOW,
           ANSI_RESET,
           ANSI_BOLD,
           inimigo->nome,
           ANSI_RESET);
    personagem_imprimir_barra("Vida Boss", inimigo->vida, inimigo->vidaMaxima, 32);
    if (estado) {
        if (estado->queimandoTurnos > 0) {
            printf("  - Em chamas por %d turno(s).\n", estado->queimandoTurnos);
        }
        if (estado->atordoadoTurnos > 0) {
            printf("  - Atordoado por %d turno(s).\n", estado->atordoadoTurnos);
        }
        if (estado->ataqueReduzidoTurnos > 0) {
            printf("  - Ataque reduzido em %d por %d turno(s).\n",
                   estado->penalidadeAtaque,
                   estado->ataqueReduzidoTurnos);
        }
    }
    puts("--------------------------------------------");
    printf("%sHer").

static int menuAcaoJogador(const Personagem *jogador) {
    printf("\nTurno de %s\n", jogador->nome);
    puts("1) Atacar");
    puts("2) Habilidade");
    puts("3) Item");
    puts("4) Defender");
    puts("5) Jogada tatica");
    printf("Escolha: ");
    int opcao = 0;
    if (scanf("%d", &opcao) != 1) {
        scanf("%*s");
        opcao = 0;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* limpa buffer */
    }
    return opcao;
}

static Personagem *aliadoMaisFerido(GrupoJogadores *grupo) {
    if (!grupo) {
        return NULL;
    }
    Personagem *escolhido = NULL;
    int menorPorcentagem = 101;
    for (int i = 0; i < grupo->quantidade; ++i) {
        Personagem *p = &grupo->jogadores[i];
        if (!personagem_esta_vivo(p) || p->vidaMaxima <= 0) {
            continue;
        }
        int porcentagem = (p->vidaAtual * 100) / p->vidaMaxima;
        if (!escolhido || porcentagem < menorPorcentagem) {
            menorPorcentagem = porcentagem;
            escolhido = p;
        }
    }
    return escolhido;
}

static int executarAtaqueBasico(Personagem *player, Inimigo *inimigo) {
    int rolagem = rolar_d20();
    int modificador = personagem_modificador(player, ATR_STR);
    int totalAtaque = rolagem + modificador + player->bonusAtaque;
    printf("%s rola %d + %d + bonus %d = %d\n",
           player->nome,
           rolagem,
           modificador,
           player->bonusAtaque,
           totalAtaque);
    if (rolagem == 1) {
        puts("Falha critica!");
        return 0;
    }
    if (rolagem == 20 || totalAtaque >= inimigo->defesa) {
        int dano = rolar_dado(6) + modificador + player->bonusAtaque;
        if (rolagem == 20) {
            dano += rolar_dado(6);
            puts("Acerto critico!");
        }
        if (dano < 1) {
            dano = 1;
        }
        inimigo->vida -= dano;
        printf("%s causa %d de dano.\n", player->nome, dano);
        return dano;
    }
    puts("O ataque erra.");
    return 0;
}

static void usarHabilidade(Personagem *player,
                           GrupoJogadores *grupo,
                           Inimigo *inimigo,
                           EstadoInimigo *estado) {
    TipoHabilidade opcoes[HAB_TOTAL];
    int disponiveis = habilidade_listarDisponiveis(player, opcoes, HAB_TOTAL);
    if (disponiveis == 0) {
        return;
    }
    printf("Escolha a habilidade: ");
    int escolha = 0;
    if (scanf("%d", &escolha) != 1) {
        scanf("%*s");
        escolha = 0;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* limpa */
    }
    if (escolha < 1 || escolha > disponiveis) {
        puts("Opcao invalida.");
        return;
    }
    TipoHabilidade habilidade = opcoes[escolha - 1];
    if (!personagem_habilidade_pronta(player, habilidade)) {
        puts("Habilidade em recarga!");
        return;
    }
    int recarga = habilidade_recarga(habilidade);
    switch (habilidade) {
        case HAB_GUERREIRO_GOLPE_TITANICO: {
            int rolagem = rolar_d20();
            int modificador = personagem_modificador(player, ATR_STR) + 2;
            printf("%s investe com Golpe Titanico (%d + %d).\n", player->nome, rolagem, modificador);
            if (rolagem == 1) {
                puts("O inimigo desvia por pouco!");
                break;
            }
            if (rolagem == 20 || (rolagem + modificador) >= inimigo->defesa) {
                int dano = rolar_dado(10) + modificador + player->nivel;
                inimigo->vida -= dano;
                estado->atordoadoTurnos = 1;
                printf("Golpe Titanico causa %d e atordoa o inimigo!\n", dano);
            } else {
                puts("O golpe ricocheteia na carapaca inimiga.");
            }
            break;
        }
        case HAB_GUERREIRO_GRITO_GUERRA: {
            puts("O grito ecoa e reacende a coragem do grupo!");
            for (int i = 0; i < grupo->quantidade; ++i) {
                Personagem *aliado = &grupo->jogadores[i];
                if (!personagem_esta_vivo(aliado)) {
                    continue;
                }
                if (aliado->bonusAtaque < 2) {
                    aliado->bonusAtaque = 2;
                }
                aliado->buffAtaqueTurnos = 2;
                if (aliado->bonusEsquiva < 2) {
                    aliado->bonusEsquiva = 2;
                }
                if (aliado->buffEsquivaTurnos < 2) {
                    aliado->buffEsquivaTurnos = 2;
                }
            }
            break;
        }
        case HAB_GUERREIRO_IMPACTO_SISMICO: {
            int dano = rolar_dado(12) + personagem_modificador(player, ATR_STR) + player->nivel;
            if (dano < 5) {
                dano = 5;
            }
            inimigo->vida -= dano;
            estado->atordoadoTurnos = 1;
            printf("Impacto sismico ignora defesas e causa %d de dano!\n", dano);
            break;
        }
        case HAB_MAGO_CHAMAS_ANTIGAS: {
            int rolagem = rolar_d20();
            int modificador = personagem_modificador(player, ATR_INT) + 3;
            printf("Chamas ancestrais rugem (%d + %d).\n", rolagem, modificador);
            if (rolagem == 1) {
                puts("A magia falha e some em fagulhas.");
                break;
            }
            if (rolagem == 20 || (rolagem + modificador) >= inimigo->defesa) {
                int dano = rolar_dado(8) + modificador;
                if (dano < 1) {
                    dano = 1;
                }
                inimigo->vida -= dano;
                estado->queimandoTurnos = 2;
                estado->danoQueimadura = 4 + personagem_modificador(player, ATR_INT);
                if (estado->danoQueimadura < 3) {
                    estado->danoQueimadura = 3;
                }
                puts("O inimigo entra em combustao!");
            } else {
                puts("As chamas passam raspando.");
            }
            break;
        }
        case HAB_MAGO_BARREIRA_ARCANA: {
            int poder = 8 + personagem_modificador(player, ATR_INT);
            if (poder < 5) {
                poder = 5;
            }
            for (int i = 0; i < grupo->quantidade; ++i) {
                Personagem *aliado = &grupo->jogadores[i];
                if (!personagem_esta_vivo(aliado)) {
                    continue;
                }
                aliado->escudoTemporario += poder;
            }
            printf("Uma cupula arcana absorvera %d de dano para cada aliado.\n", poder);
            break;
        }
        case HAB_MAGO_TEMPESTADE_ARCANA: {
            int pulsos = 3;
            int danoTotal = 0;
            for (int i = 0; i < pulsos; ++i) {
                int dano = rolar_dado(6) + personagem_modificador(player, ATR_INT);
                if (dano < 2) {
                    dano = 2;
                }
                danoTotal += dano;
            }
            inimigo->vida -= danoTotal;
            estado->queimandoTurnos = 3;
            estado->danoQueimadura = 5 + personagem_modificador(player, ATR_INT);
            if (estado->danoQueimadura < 3) {
                estado->danoQueimadura = 3;
            }
            estado->ataqueReduzidoTurnos = 2;
            estado->penalidadeAtaque = 3;
            printf("Tempestade arcana devasta o chefe em %d de dano e enfraquece seus ataques!\n", danoTotal);
            break;
        }
        case HAB_ARQUEIRO_CHUVA_FLECHAS: {
            int flechas = 3 + (rolar_dado(2) - 1);
            int danoTotal = 0;
            for (int i = 0; i < flechas; ++i) {
                int dano = rolar_dado(4) + personagem_modificador(player, ATR_AGI) + 1;
                if (dano < 1) {
                    dano = 1;
                }
                danoTotal += dano;
            }
            inimigo->vida -= danoTotal;
            printf("Uma chuva de %d flechas causa %d de dano!\n", flechas, danoTotal);
            break;
        }
        case HAB_ARQUEIRO_TIRO_PRECISO: {
            int rolagem = rolar_d20();
            int total = rolagem + personagem_modificador(player, ATR_AGI) + 4;
            printf("Tiro preciso (%d + %d).\n", rolagem, total - rolagem);
            if (rolagem == 1) {
                puts("O disparo falha no ultimo instante.");
                break;
            }
            if (rolagem == 20 || total >= inimigo->defesa + 2) {
                int dano = rolar_dado(10) + personagem_modificador(player, ATR_AGI) + player->bonusAtaque;
                inimigo->vida -= dano;
                printf("A flecha atravessa a armadura causando %d!\n", dano);
            } else {
                puts("O alvo se protege atras de um escudo.");
            }
            break;
        }
        case HAB_ARQUEIRO_REDE_IMOBILIZANTE:
            estado->atordoadoTurnos = 1;
            printf("A rede prende o chefe, atrasando o proximo ataque!\n");
            break;
        case HAB_CURANDEIRO_LUZ_REGENERADORA: {
            int totalCurado = 0;
            for (int i = 0; i < grupo->quantidade; ++i) {
                Personagem *aliado = &grupo->jogadores[i];
                if (!personagem_esta_vivo(aliado)) {
                    continue;
                }
                int cura = rolar_dado(6) + personagem_modificador(player, ATR_INT) + 2;
                if (cura < 3) {
                    cura = 3;
                }
                personagem_curar(aliado, cura);
                totalCurado += cura;
            }
            printf("A luz revitaliza o grupo (%d pontos de vida ao todo).\n", totalCurado);
            break;
        }
        case HAB_CURANDEIRO_ESCUDO_DIVINO: {
            Personagem *alvo = aliadoMaisFerido(grupo);
            if (!alvo) {
                puts("Nao ha aliados para proteger.");
                break;
            }
            int escudo = 10 + personagem_modificador(player, ATR_INT);
            if (escudo < 6) {
                escudo = 6;
            }
            alvo->escudoTemporario += escudo;
            alvo->bonusEsquiva = 4;
            alvo->buffEsquivaTurnos = 2;
            printf("%s e envolvido por um escudo divino de %d pontos!\n", alvo->nome, escudo);
            break;
        }
        case HAB_CURANDEIRO_CANCAO_RENOVADORA: {
            puts("Uma cancao suave percorre o campo e renova as energias do grupo.");
            for (int i = 0; i < grupo->quantidade; ++i) {
                Personagem *aliado = &grupo->jogadores[i];
                if (!personagem_esta_vivo(aliado)) {
                    continue;
                }
                int cura = 5 + personagem_modificador(player, ATR_INT);
                if (cura < 3) {
                    cura = 3;
                }
                personagem_curar(aliado, cura);
                personagem_reduzir_cooldowns(aliado);
            }
            break;
        }
        default:
            recarga = 0;
            break;
    }
    if (recarga > 0) {
        personagem_colocar_cooldown(player, habilidade, recarga);
    }
}

static void jogadaTatica(Personagem *player) {
    puts("\nVoce recua um passo e estuda o campo de batalha...");
    int rolagem = rolar_d20();
    int modificador = personagem_modificador(player, ATR_INT);
    int total = rolagem + modificador;
    printf("Analise tatica: %d + %d = %d\n", rolagem, modificador, total);
    if (rolagem == 1) {
        puts("Voce se distrai e nao encontra abertura.");
        return;
    }
    if (total >= 13 || rolagem == 20) {
        int bonus = 2 + (player->nivel / 4);
        if (rolagem == 20) {
            bonus += 1;
        }
        if (player->bonusAtaque < bonus) {
            player->bonusAtaque = bonus;
        }
        player->buffAtaqueTurnos = 2;
        puts("Plano formado! O proximo ataque tera vantagem numerica.");
    } else {
        puts("Os movimentos do inimigo continuam um misterio.");
    }
}

static void usarItem(Personagem *player) {
    int cura = personagem_usar_pocao(player);
    if (cura > 0) {
        printf("%s usa uma pocao e recupera %d de vida.\n", player->nome, cura);
    } else {
        puts("Sem pocoes disponiveis!");
    }
}

static void defenderJogador(Personagem *player) {
    player->bonusEsquiva = 4;
    player->buffEsquivaTurnos = 1;
    puts("Postura defensiva adotada.");
}

static void prepararOrdenacao(Personagem *ordem[], int valores[], GrupoJogadores *grupo, int *total) {
    *total = 0;
    Personagem *temp[MAX_JOGADORES];
    int iniciativas[MAX_JOGADORES];
    for (int i = 0; i < grupo->quantidade; ++i) {
        Personagem *p = &grupo->jogadores[i];
        if (!personagem_esta_vivo(p)) {
            continue;
        }
        int rolagem = rolar_d20();
        int iniciativa = rolagem + personagem_modificador(p, ATR_AGI);
        temp[*total] = p;
        iniciativas[*total] = iniciativa;
        *total += 1;
    }
    for (int i = 0; i < *total; ++i) {
        ordem[i] = temp[i];
        valores[i] = iniciativas[i];
    }
    for (int i = 0; i < *total; ++i) {
        for (int j = i + 1; j < *total; ++j) {
            if (valores[j] > valores[i]) {
                int t = valores[i];
                valores[i] = valores[j];
                valores[j] = t;
                Personagem *tp = ordem[i];
                ordem[i] = ordem[j];
                ordem[j] = tp;
            }
        }
    }
}

static Personagem *escolherAlvoAleatorio(GrupoJogadores *grupo) {
    Personagem *vivos[MAX_JOGADORES];
    int total = 0;
    for (int i = 0; i < grupo->quantidade; ++i) {
        if (personagem_esta_vivo(&grupo->jogadores[i])) {
            vivos[total++] = &grupo->jogadores[i];
        }
    }
    if (total == 0) {
        return NULL;
    }
    int indice = rolar_intervalo(0, total - 1);
    return vivos[indice];
}

static void ataqueInimigo(GrupoJogadores *grupo, Inimigo *inimigo) {
    Personagem *alvo = escolherAlvoAleatorio(grupo);
    if (!alvo) {
        return;
    }
    int rolagemBruta = rolar_d20();
    int rolagem = rolagemBruta + inimigo->ataqueBonus;
    int defesa = alvo->defesaBase + alvo->bonusEsquiva + alvo->bonusSorte;
    printf("%s ataca %s com %d contra defesa %d\n", inimigo->nome, alvo->nome, rolagem, defesa);
    if (rolagemBruta == 20) {
        int dano = rolar_dado(inimigo->facesDano) + rolar_dado(inimigo->facesDano);
        personagem_aplicar_dano(alvo, dano);
        printf("Acerto critico! %s sofre %d de dano.\n", alvo->nome, dano);
        return;
    }
    if (rolagem >= defesa) {
        int dano = rolar_dado(inimigo->facesDano) + inimigo->dadoDano;
        if (dano < 1) {
            dano = 1;
        }
        personagem_aplicar_dano(alvo, dano);
        printf("%s causa %d de dano em %s.\n", inimigo->nome, dano, alvo->nome);
    } else {
        printf("%s erra %s.\n", inimigo->nome, alvo->nome);
    }
}

static void prepararNovaRodada(GrupoJogadores *grupo) {
    for (int i = 0; i < grupo->quantidade; ++i) {
        personagem_reduzir_cooldowns(&grupo->jogadores[i]);
        personagem_atualizar_buffs(&grupo->jogadores[i]);
    }
}

static void distribuirXP(GrupoJogadores *grupo, int xpTotal) {
    int vivos = grupo_jogadores_vivos(grupo);
    if (vivos <= 0) {
        return;
    }
    int xpCada = xpTotal / vivos;
    if (xpCada <= 0) {
        xpCada = 1;
    }
    for (int i = 0; i < grupo->quantidade; ++i) {
        if (personagem_esta_vivo(&grupo->jogadores[i])) {
            personagem_ganhar_xp(&grupo->jogadores[i], xpCada);
        }
    }
}

static void distribuirLoot(GrupoJogadores *grupo) {
    puts("\nDistribuindo loot...");
    for (int i = 0; i < grupo->quantidade; ++i) {
        Personagem *p = &grupo->jogadores[i];
        if (!personagem_esta_vivo(p)) {
            continue;
        }
        int chance = 20 + p->atributos[ATR_LCK];
        int rolagem = rolar_intervalo(1, 100);
        if (rolagem <= chance) {
            p->inventarioPocoes += 1;
            printf("%s encontrou uma pocao extra! (%d no inventario)\n", p->nome, p->inventarioPocoes);
        }
    }
}

void combate_iniciar(GrupoJogadores *grupo) {
    if (!grupo || grupo_jogadores_vivos(grupo) == 0) {
        puts("Nenhum jogador vivo para combater.");
        return;
    }
    Inimigo inimigo = gerarInimigo(grupo);
    EstadoInimigo estado = {0};
    puts("\nUm inimigo poderoso surge!");
    while (inimigo.vida > 0 && grupo_jogadores_vivos(grupo) > 0) {
        exibirStatusGrupo(grupo, &inimigo);
        Personagem *ordem[MAX_JOGADORES];
        int iniciativas[MAX_JOGADORES];
        int totalOrdens = 0;
        prepararOrdenacao(ordem, iniciativas, grupo, &totalOrdens);
        for (int i = 0; i < totalOrdens && inimigo.vida > 0; ++i) {
            Personagem *atual = ordem[i];
            if (!personagem_esta_vivo(atual)) {
                continue;
            }
            int turnoResolvido = 0;
            while (!turnoResolvido) {
                int escolha = menuAcaoJogador(atual);
                switch (escolha) {
                    case TURNO_ATACAR:
                        executarAtaqueBasico(atual, &inimigo);
                        turnoResolvido = 1;
                        break;
                    case TURNO_HABILIDADE:
                        usarHabilidade(atual, grupo, &inimigo, &estado);
                        turnoResolvido = 1;
                        break;
                    case TURNO_ITEM:
                        usarItem(atual);
                        turnoResolvido = 1;
                        break;
                    case TURNO_DEFENDER:
                        defenderJogador(atual);
                        turnoResolvido = 1;
                        break;
                    case TURNO_TATICA:
                        jogadaTatica(atual);
                        turnoResolvido = 1;
                        break;
                    default:
                        puts("Opcao invalida.");
                        break;
                }
            }
        }
        if (inimigo.vida <= 0) {
            break;
        }
        if (estado.queimandoTurnos > 0) {
            inimigo.vida -= estado.danoQueimadura;
            if (inimigo.vida < 0) {
                inimigo.vida = 0;
            }
            printf("As chamas antigas consomem %s por %d de dano!\n",
                   inimigo.nome,
                   estado.danoQueimadura);
            estado.queimandoTurnos -= 1;
        }
        if (inimigo.vida <= 0) {
            break;
        }
        if (estado.atordoadoTurnos > 0) {
            printf("%s ainda esta atordoado e perde o turno!\n", inimigo.nome);
            estado.atordoadoTurnos -= 1;
        } else {
            ataqueInimigo(grupo, &inimigo);
        }
        prepararNovaRodada(grupo);
    }
    if (inimigo.vida <= 0) {
        printf("\nO grupo derrotou %s!\n", inimigo.nome);
        distribuirXP(grupo, inimigo.recompensaXP);
        distribuirLoot(grupo);
    } else {
        puts("Todos os jogadores cairam. O inimigo prevaleceu.");
    }
}
