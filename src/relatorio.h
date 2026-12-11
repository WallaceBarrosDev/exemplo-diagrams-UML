#ifndef RELATORIO_H
#define RELATORIO_H

#include <stddef.h>
#include "modelo.h"

int relatorio_filmes_mais_locados(LinhaRelatorio *saida, int maximo,
                                  char *erro, size_t tam_erro);
int relatorio_exportar(const char *caminho, char *erro, size_t tam_erro);

#endif /* RELATORIO_H */
