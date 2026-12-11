#ifndef LOCACAO_H
#define LOCACAO_H

#include <stddef.h>
#include "modelo.h"

int locacao_listar(Locacao *saida, int maximo);
int locacao_buscar_id(int id, Locacao *saida);
int locacao_listar_itens(int locacao_id, ItemLocacao *saida, int maximo);

int locacao_realizar(int socio_id, int funcionario_id,
                     const int *filme_ids, const int *quantidades, int total,
                     const char *data_prevista,
                     int *novo_id, char *erro, size_t tam_erro);

int locacao_finalizar(int id, char *erro, size_t tam_erro);
int locacao_cancelar(int id, char *erro, size_t tam_erro);
int locacao_contabiliza_status(const char *status);

#endif /* LOCACAO_H */
