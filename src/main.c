#include <stdio.h>

#include "menu.h"
#include "persistencia.h"

int main(void) {
    if (dados_inicializar() != 0) {
        fprintf(stderr, "Erro: nao foi possivel criar o diretorio de dados.\n");
        return 1;
    }

    aplicacao_executar();
    return 0;
}
