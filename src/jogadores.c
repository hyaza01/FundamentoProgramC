#include <stdio.h>
#include <string.h>

#include "../include/jogadores.h"

void grupo_inicializar(GrupoJogadores *grupo) {
    if (!grupo) {
        return;
    }
    memset(grupo, 0, sizeof(GrupoJogadores));
}

Personagem *grupo_obter_jogador(GrupoJogadores *grupo, int indice) {
    if (!grupo || indice < 0 || indice >= grupo->quantidade) {
        return NULL;
    }
    return &grupo->jogadores[indice];
}

const Personagem *grupo_obter_const(const GrupoJogadores *grupo, int indice) {
    if (!grupo || indice < 0 || indice >= grupo->quantidade) {
        return NULL;
    }
    return &grupo->jogadores[indice];
}

int grupo_adicionar_jogador(GrupoJogadores *grupo, const Personagem *jogador) {
    if (!grupo || !jogador || grupo->quantidade >= MAX_JOGADORES) {
        return 0;
    }
    grupo->jogadores[grupo->quantidade] = *jogador;
    grupo->quantidade += 1;
    return 1;
}

int grupo_jogadores_vivos(const GrupoJogadores *grupo) {
    if (!grupo) {
        return 0;
    }
    int vivos = 0;
    for (int i = 0; i < grupo->quantidade; ++i) {
        if (personagem_esta_vivo(&grupo->jogadores[i])) {
            vivos += 1;
        }
    }
    return vivos;
}

void grupo_exibir(const GrupoJogadores *grupo) {
    if (!grupo) {
        return;
    }
    printf("\n=== Grupo (%d jogadores) ===\n", grupo->quantidade);
    for (int i = 0; i < grupo->quantidade; ++i) {
        const Personagem *p = &grupo->jogadores[i];
        printf("%d) %s - Classe: %s%s\n",
               i + 1,
               p->nome,
               personagem_nome_classe(p->classe),
               personagem_esta_vivo(p) ? "" : " (caido)");
        personagem_imprimir_barra("Vida", p->vidaAtual, p->vidaMaxima, 24);
    }
}

int grupo_salvar(const GrupoJogadores *grupo, const char *caminho) {
    if (!grupo || !caminho) {
        return 0;
    }
    FILE *arquivo = fopen(caminho, "wb");
    if (!arquivo) {
        perror("Erro ao abrir save do grupo");
        return 0;
    }
    size_t gravados = fwrite(grupo, sizeof(GrupoJogadores), 1, arquivo);
    fclose(arquivo);
    return gravados == 1;
}

int grupo_carregar(GrupoJogadores *grupo, const char *caminho) {
    if (!grupo || !caminho) {
        return 0;
    }
    FILE *arquivo = fopen(caminho, "rb");
    if (!arquivo) {
        return 0;
    }
    size_t lidos = fread(grupo, sizeof(GrupoJogadores), 1, arquivo);
    fclose(arquivo);
    if (lidos == 1) {
        if (grupo->quantidade < 0 || grupo->quantidade > MAX_JOGADORES) {
            grupo_inicializar(grupo);
            return 0;
        }
        return 1;
    }
    grupo_inicializar(grupo);
    return 0;
}
