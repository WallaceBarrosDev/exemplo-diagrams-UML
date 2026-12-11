#ifndef ATOR_H
#define ATOR_H

#include <stddef.h>
#include "modelo.h"

int ator_listar(Ator *saida, int maximo);
int ator_buscar_id(int id, Ator *saida);
int ator_buscar_nome(const char *nome, Ator *saida);
int ator_criar(const char *nome, const char *data_nascimento,
               int *novo_id, char *erro, size_t tam_erro);
int ator_atualizar(int id, const char *nome, const char *data_nascimento,
                   char *erro, size_t tam_erro);
int ator_excluir(int id, char *erro, size_t tam_erro);
int ator_possui_filmes(int id);

#endif /* ATOR_H */
