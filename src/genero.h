#ifndef GENERO_H
#define GENERO_H

#include <stddef.h>
#include "modelo.h"

int genero_listar(Genero *saida, int maximo);
int genero_buscar_id(int id, Genero *saida);
int genero_buscar_nome(const char *nome, Genero *saida);
int genero_criar(const char *nome, const char *descricao, int *novo_id,
                 char *erro, size_t tam_erro);
int genero_atualizar(int id, const char *nome, const char *descricao,
                     char *erro, size_t tam_erro);
int genero_excluir(int id, char *erro, size_t tam_erro);
int genero_possui_filmes(int id);

#endif /* GENERO_H */
