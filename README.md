# RPG de Dados em C

Sistema de RPG de terminal escrito em C99 que demonstra rolagens de dados, testes de atributo e combate tatico por turnos com habilidades em recarga. O codigo foi separado em modulos `.c/.h` para facilitar expansoes futuras.

## Requisitos Atendidos
- `rolar_dado` e auxiliares em `arquivos.[ch]` encapsulam todas as rolagens (D20, D6, D8 ou intervalos customizados).
- `struct Personagem` guarda STR, AGI, CON, INT e LCK alem de vida, nivel, XP, defesa, buffs temporarios e cooldowns das habilidades especiais.
- Nivel/XP: `personagem_ganhar_xp` calcula a meta seguinte, sobe nivel, ajusta atributos e restaura vida ao evoluir.
- Habilidades com cooldown:
  - Golpe Poderoso (burst em D8).
  - Esquiva Rapida (buff de esquiva).
  - Cura Menor (cura via INT).
  - Sorte Extra (vantagem temporaria).
- Combate em `combate.[ch]`: ataques usam D20, dano usa D6/D8, critico/ falha critica sao tratados, ha menu de acoes e verificacao de fuga.
- Eventos fora do combate (`mapa.c`) executam testes de atributo com DC configuravel e recompensam/punem conforme o resultado.

## Modulos Principais
- `arquivos.[ch]`: utilitarios de rolagem de dados.
- `personagem.[ch]`: definicao da ficha, buffs, nivel e cooldown.
- `baralho.[ch]`: tabela das habilidades (nome, descricao e recarga).
- `combate.[ch]`: laco de combate por turnos, menu de acoes, calculo de criticos e acao dos inimigos.
- `mapa.[ch]`: eventos narrativos que executam testes de atributo para STR/AGI/CON/INT/LCK.
- `jogo.[ch]` + `main.c`: loop principal com menu textual (status, eventos, combate e descanso).

## Como Compilar
```bash
make
```
O Makefile ja adiciona `-Wall -Wextra -pedantic -std=c99` e inclui os headers via `-Iinclude`.

## Como Executar
```bash
make run
```
Ou rode `./rpg` (Windows: `rpg.exe`).

## Fluxo Rapido
1. Crie o heroi informando apenas o nome (valores base sao atribuidos automaticamente).
2. Use o menu principal para ver status, participar de eventos de atributo, iniciar combates ou descansar.
3. Cada combate concede XP proporcional ao nivel do inimigo. Ao subir de nivel, vida e atributos sao atualizados e os cooldowns sao reajustados.
4. Eventos utilizam D20 + modificador do atributo exigido. Sucessos concedem XP, falhas aplicam dano.
5. Descansar restaura boa parte da vida e zera os cooldowns, permitindo outra rodada de aventuras.

## Estrutura de Pastas
```
include/
    arquivos.h
    baralho.h
    combate.h
    jogo.h
    mapa.h
    personagem.h
src/
    arquivos.c
    baralho.c
    combate.c
    jogo.c
    main.c
    mapa.c
    personagem.c
Makefile
README.md
```


