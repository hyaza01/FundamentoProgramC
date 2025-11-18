// Implementa eventos narrativos baseados em testes de atributo.

#include <stdio.h>
#include <stdlib.h>

#include "../include/arquivos.h"
#include "../include/mapa.h"

typedef struct {
    const char *descricao;
    TipoAtributo atributo;
    int dificuldade;
    int recompensaXP;
    int danoFalha;
} EventoAtributo;

static const EventoAtributo EVENTOS[] = {
    {
        "Voce precisa erguer um portao enferrujado.",
        ATR_STR,
        14,
        35,
        8
    },
    {
        "Trapaceiros armam uma emboscada. Reaja rapidamente!",
        ATR_AGI,
        13,
        30,
        6
    },
    {
        "Um fungo toxico tenta envenena-lo.",
        ATR_CON,
        12,
        25,
        7
    },
    {
        "Um enigma arcano bloqueia o caminho.",
        ATR_INT,
        15,
        40,
        0
    },
    {
        "Uma moeda brilhante rola por um abismo, tente pega-la.",
        ATR_LCK,
        12,
        30,
        5
    }
};

static void resolverEvento(Personagem *p, const EventoAtributo *evento) {
    if (!p || !evento) {
        return;
    }
    printf("\nEvento: %s\n", evento->descricao);
    int rolagem = rolar_d20();
    if (p->bonusSorte > 0) {
        int rolagemExtra = rolar_d20();
        rolagem = rolagemExtra > rolagem ? rolagemExtra : rolagem;
    }
    int total = rolagem + personagem_modificador(p, evento->atributo);
    printf("Rolagem: %d + Mod(%d) = %d vs Dificuldade %d\n",
           rolagem,
           personagem_modificador(p, evento->atributo),
           total,
           evento->dificuldade);
    if (rolagem == 20 || total >= evento->dificuldade) {
        printf("Sucesso! Voce ganha %d XP.\n", evento->recompensaXP);
        personagem_ganhar_xp(p, evento->recompensaXP);
    } else if (rolagem == 1) {
        int dano = evento->danoFalha + 2;
        printf("Falha critica! Recebe %d de dano.\n", dano);
        personagem_aplicar_dano(p, dano);
    } else {
        printf("Falha. Sofre %d de dano.\n", evento->danoFalha);
        personagem_aplicar_dano(p, evento->danoFalha);
    }
}

static int lerOpcao(const char *pergunta, int minimo, int maximo) {
    int escolha = minimo;
    do {
        printf("%s ", pergunta);
        if (scanf("%d", &escolha) != 1) {
            scanf("%*s");
            escolha = minimo;
        }
    } while (escolha < minimo || escolha > maximo);
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* limpa */
    }
    return escolha;
}

static void narrativa_ruinas(Personagem *p) {
    puts("\n=== Cronicas do Desfiladeiro da Nevoa ===");
    puts("Voces chegam a uma fenda antiga onde o vento carrega vozes de herois esquecidos.");
    puts("Dois caminhos se abrem diante de voce:");
    puts("1) A Trilha Sombria entre colunas quebradas.");
    puts("2) A Ponte Rachada sobre um abismo iluminado pela lua.");
    int caminho = lerOpcao("Escolha seu rumo (1-2):", 1, 2);
    if (caminho == 1) {
        resolverEvento(p, &(EventoAtributo){
            "As sombras testam seus reflexos.",
            ATR_AGI,
            13,
            35,
            7
        });
    } else {
        resolverEvento(p, &(EventoAtributo){
            "A ponte reclama o seu peso.",
            ATR_CON,
            14,
            40,
            8
        });
    }

    puts("\nMais adiante, laminas velhas juncam o chao. Duas armas chamam sua atencao:");
    puts("1) Um machado gasto, pesado e fiel.");
    puts("2) Um arco leve de galhos prateados.");
    puts("3) Ignore ambos, pode ser uma armadilha.");
    int arma = lerOpcao("O que fazer (1-3):", 1, 3);
    if (arma == 1) {
        int bonus = 2 + personagem_modificador(p, ATR_STR);
        if (bonus < 1) {
            bonus = 1;
        }
        p->bonusAtaque = bonus;
        p->buffAtaqueTurnos = 3;
        puts("O peso familiar do machado reforca seus golpes futuros!");
    } else if (arma == 2) {
        p->bonusEsquiva = 3;
        p->buffEsquivaTurnos = 2;
        puts("Os fios do arco vibram e voce se move como o vento.");
    } else {
        personagem_ganhar_xp(p, 15);
        puts("Voce deixa as armas para tras, ganhando tempo para observar melhor o terreno (+15 XP).");
    }

    puts("\nEntre pilares partidos repousa um bau cravejado de runas. Ele pulsa com luz azul.");
    puts("1) Abrir o bau misterioso.");
    puts("2) Deixar que o segredo permaneca selado.");
    int bau = lerOpcao("Abrir? (1-2):", 1, 2);
    if (bau == 1) {
        int rolagem = rolar_d20();
        printf("Voce gira as travas: rolagem %d...\n", rolagem);
        if (rolagem == 1) {
            puts("Armadilhas! Agulhas envenenadas saltam do interior.");
            personagem_aplicar_dano(p, 10);
        } else if (rolagem >= 12 || rolagem == 20) {
            int xp = 50 + personagem_modificador(p, ATR_LCK) * 5;
            if (xp < 20) {
                xp = 20;
            }
            personagem_ganhar_xp(p, xp);
            p->inventarioPocoes += 1;
            puts("Encontrou moedas, pergaminhos e uma pocao adicional!");
        } else {
            puts("O bau estava vazio... mas pelo menos nada explodiu.");
        }
    } else {
        puts("Voce recua, anotando o simbolo do bau para uma investigacao futura.");
    }

    puts("\nO eco das ruinas fica para tras. Voce retorna ao acampamento com uma nova historia para contar.");
}

void eventos_executar(Personagem *p) {
    if (!p) {
        return;
    }
    int chanceNarrativa = rolar_d20();
    if (chanceNarrativa >= 11) {
        narrativa_ruinas(p);
        return;
    }
    size_t quantidade = sizeof(EVENTOS) / sizeof(EVENTOS[0]);
    size_t indice = (size_t)rolar_intervalo(0, (int)quantidade - 1);
    resolverEvento(p, &EVENTOS[indice]);
}


