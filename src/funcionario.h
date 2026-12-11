#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H

#include <stddef.h>
#include "modelo.h"

int funcionario_listar(Funcionario *saida, int maximo);
int funcionario_buscar_id(int id, Funcionario *saida);
int funcionario_buscar_cpf(const char *cpf, Funcionario *saida);

int funcionario_criar(const char *nome, const char *cpf, const char *telefone,
                      const char *email, int *novo_id, char *erro,
                      size_t tam_erro);

int funcionario_atualizar(int id, const char *nome, const char *cpf,
                          const char *telefone, const char *email,
                          char *erro, size_t tam_erro);

int funcionario_excluir(int id, char *erro, size_t tam_erro);
int funcionario_possui_locacoes(int id);

#endif /* FUNCIONARIO_H */
