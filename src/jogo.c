#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/combate.h"
#include "../include/jogadores.h"
#include "../include/jogo.h"
#include "../include/mapa.h"
#include "../include/personagem.h"

#define SAVE_PATH "data/grupo.dat"

static void narrarContextoInicial(void) {
    puts("\nO Reino de Bruma Alta implora por herois.");
    puts("Rumores apontam que o Desfiladeiro da Nevoa voltou a sussurrar nomes antigos.");
    puts("Cada incursao que voce realiza molda esta cronica cooperativa.");
}

static void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descarta */
    }
}

static void descansarJogador(Personagem *p) {
    if (!p) {
        return;
    }
    int cura = p->vidaMaxima / 2;
    if (cura < 8) {
        cura = 8;
    }
    personagem_curar(p, cura);
    for (int i = 0; i < HAB_TOTAL; ++i) {
        personagem_colocar_cooldown(p, i, 0);
    }
    p->bonusEsquiva = 0;
    p->bonusSorte = 0;
    p->bonusAtaque = 0;
    p->buffEsquivaTurnos = 0;
    p->buffSorteTurnos = 0;
    p->buffAtaqueTurnos = 0;
    p->escudoTemporario = 0;
    printf("%s descansa e recupera forcas. Vida atual %d/%d.\n",
           p->nome,
           p->vidaAtual,
           p->vidaMaxima);
}

static ClasseTipo escolherClasse(void) {
    puts("Escolha a classe:");
    puts("1) Guerreiro");
    puts("2) Mago");
    puts("3) Arqueiro");
    puts("4) Curandeiro");
    printf("Opcao: ");
    int opcao = 0;
    if (scanf("%d", &opcao) != 1) {
        scanf("%*s");
        opcao = 0;
    }
    limparEntrada();
    switch (opcao) {
        case 1: return CLASSE_GUERREIRO;
        case 2: return CLASSE_MAGO;
        case 3: return CLASSE_ARQUEIRO;
        case 4: return CLASSE_CURANDEIRO;
        default: return CLASSE_GUERREIRO;
    }
}

static void criarGrupo(GrupoJogadores *grupo) {
    if (!grupo) {
        return;
    }
    grupo_inicializar(grupo);
    int total = 0;
    do {
        printf("Quantidade de jogadores (1-%d): ", MAX_JOGADORES);
        if (scanf("%d", &total) != 1) {
            scanf("%*s");
            total = 0;
        }
        limparEntrada();
    } while (total < 1 || total > MAX_JOGADORES);
    for (int i = 0; i < total; ++i) {
        char nome[MAX_NOME];
        printf("Nome do jogador %d: ", i + 1);
        if (fgets(nome, sizeof(nome), stdin) == NULL) {
            strcpy(nome, "Aventureiro");
        }
        nome[strcspn(nome, "\r\n")] = '\0';
        ClasseTipo classe = escolherClasse();
        Personagem novo;
        personagem_inicializar(&novo, nome, classe);
        grupo_adicionar_jogador(grupo, &novo);
    }
    puts("Grupo criado!");
    grupo_exibir(grupo);
}

static void mostrarMenuPrincipal(void) {
    puts("\n===== RPG Cooperativo =====");
    puts("1) Criar grupo");
    puts("2) Explorar");
    puts("3) Combate");
    puts("4) Mostrar status");
    puts("5) Salvar grupo");
    puts("6) Carregar grupo");
    puts("0) Sair");
    printf("Escolha: ");
}

static void explorarJogador(Personagem *p) {
    if (!p || !personagem_esta_vivo(p)) {
        return;
    }
    printf("\nAcoes de %s\n", p->nome);
    puts("1) Enfrentar evento");
    puts("2) Descansar");
    puts("3) Pular turno");
    printf("Escolha: ");
    int opcao = 0;
    if (scanf("%d", &opcao) != 1) {
        scanf("%*s");
        opcao = 0;
    }
    limparEntrada();
    switch (opcao) {
        case 1:
            eventos_executar(p);
            break;
        case 2:
            descansarJogador(p);
            break;
        default:
            puts("Sem acao realizada.");
            break;
    }
}

static void exploracaoGrupo(GrupoJogadores *grupo) {
    if (!grupo || grupo->quantidade == 0) {
        puts("Crie um grupo antes.");
        return;
    }
    puts("\n--- O grupo caminha pelas ruinas vivas de Selene ---");
    puts("Cada aventureiro decide como lidar com os ecos do desfiladeiro.");
    for (int i = 0; i < grupo->quantidade; ++i) {
        explorarJogador(&grupo->jogadores[i]);
    }
}

static void salvarGrupoMenu(const GrupoJogadores *grupo) {
    if (!grupo || grupo->quantidade == 0) {
        puts("Nao ha grupo para salvar.");
        return;
    }
    if (grupo_salvar(grupo, SAVE_PATH)) {
        printf("Grupo salvo em %s\n", SAVE_PATH);
    } else {
        puts("Falha ao salvar.");
    }
}

static int carregarGrupoMenu(GrupoJogadores *grupo) {
    if (grupo_carregar(grupo, SAVE_PATH)) {
        printf("Grupo carregado de %s\n", SAVE_PATH);
        return 1;
    }
    puts("Nao foi possivel carregar o arquivo de save.");
    return 0;
}

void executarJogo(void) {
    srand((unsigned)time(NULL));
    GrupoJogadores grupo;
    grupo_inicializar(&grupo);
    narrarContextoInicial();
    int executando = 1;
    while (executando) {
        mostrarMenuPrincipal();
        int opcao = -1;
        if (scanf("%d", &opcao) != 1) {
            scanf("%*s");
            opcao = -1;
        }
        limparEntrada();
        switch (opcao) {
            case 1:
                criarGrupo(&grupo);
                break;
            case 2:
                exploracaoGrupo(&grupo);
                break;
            case 3:
                combate_iniciar(&grupo);
                break;
            case 4:
                grupo_exibir(&grupo);
                for (int i = 0; i < grupo.quantidade; ++i) {
                    personagem_exibir(&grupo.jogadores[i]);
                }
                break;
            case 5:
                salvarGrupoMenu(&grupo);
                break;
            case 6:
                carregarGrupoMenu(&grupo);
                break;
            case 0:
                executando = 0;
                break;
            default:
                puts("Opcao invalida.");
                break;
        }
    }
    puts("Ate a proxima aventura!");
}
