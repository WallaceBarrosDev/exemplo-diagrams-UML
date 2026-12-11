#ifndef SOCIO_H
#define SOCIO_H

#include <stddef.h>
#include "modelo.h"

int socio_listar(Socio *saida, int maximo);
int socio_buscar_id(int id, Socio *saida);
int socio_buscar_cpf(const char *cpf, Socio *saida);

int socio_criar(const char *nome, const char *cpf, const char *telefone,
                const char *email, const char *endereco,
                int *novo_id, char *erro, size_t tam_erro);

int socio_atualizar(int id, const char *nome, const char *cpf,
                    const char *telefone, const char *email,
                    const char *endereco, char *erro, size_t tam_erro);

int socio_excluir(int id, char *erro, size_t tam_erro);
int socio_possui_locacoes(int id);
int socio_possui_locacoes_pendentes(int id);
int socio_definir_situacao(int id, int ativo, int bloqueado,
                           char *erro, size_t tam_erro);

#endif /* SOCIO_H */
