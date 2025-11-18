// Este arquivo implementa utilitarios de rolagem de dados solicitados pelo sistema.

#include <stdlib.h>
#include <time.h>

#include "../include/arquivos.h"

int rolar_dado(int lados) {
    if (lados <= 0) {
        return 0;
    }
    return (rand() % lados) + 1;
}

int rolar_d20(void) {
    return rolar_dado(20);
}

int rolar_intervalo(int minimo, int maximo) {
    if (maximo <= minimo) {
        return minimo;
    }
    return (rand() % (maximo - minimo + 1)) + minimo;
}


