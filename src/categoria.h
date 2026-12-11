#ifndef CATEGORIA_H
#define CATEGORIA_H

#include <stddef.h>
#include "modelo.h"

int categoria_listar(Categoria *saida, int maximo);
int categoria_buscar_id(int id, Categoria *saida);
int categoria_buscar_nome(const char *nome, Categoria *saida);
int categoria_criar(const char *nome, const char *descricao, int *novo_id,
                    char *erro, size_t tam_erro);
int categoria_atualizar(int id, const char *nome, const char *descricao,
                        char *erro, size_t tam_erro);
int categoria_excluir(int id, char *erro, size_t tam_erro);
int categoria_possui_filmes(int id);

#endif /* CATEGORIA_H */
