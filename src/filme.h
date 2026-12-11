#ifndef FILME_H
#define FILME_H

#include <stddef.h>
#include "modelo.h"

int filme_listar(Filme *saida, int maximo);
int filme_buscar_id(int id, Filme *saida);
int filme_buscar_titulo(const char *titulo, Filme *saida);

int filme_criar(const char *titulo, int ano, int quantidade_total,
                const int *generos, int n_generos,
                const int *categorias, int n_categorias,
                const int *atores, int n_atores,
                int *novo_id, char *erro, size_t tam_erro);

int filme_atualizar(int id, const char *titulo, int ano, int quantidade_total,
                    const int *generos, int n_generos,
                    const int *categorias, int n_categorias,
                    const int *atores, int n_atores,
                    char *erro, size_t tam_erro);

int filme_excluir(int id, char *erro, size_t tam_erro);
int filme_possui_locacoes(int id);
int filme_ajustar_disponibilidade(int id, int delta, char *erro, size_t tam_erro);
int filme_definir_ativo(int id, int ativo, char *erro, size_t tam_erro);

#endif /* FILME_H */
