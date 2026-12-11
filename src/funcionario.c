#include "funcionario.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Funcionario *funcionario) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    funcionario->id = (n > 0) ? atoi(campos[0]) : 0;
    funcionario->nome[0] = '\0';
    funcionario->cpf[0] = '\0';
    funcionario->telefone[0] = '\0';
    funcionario->email[0] = '\0';
    if (n > 1) {
        snprintf(funcionario->nome, sizeof(funcionario->nome), "%s", campos[1]);
    }
    if (n > 2) {
        snprintf(funcionario->cpf, sizeof(funcionario->cpf), "%s", campos[2]);
    }
    if (n > 3) {
        snprintf(funcionario->telefone, sizeof(funcionario->telefone), "%s",
                 campos[3]);
    }
    if (n > 4) {
        snprintf(funcionario->email, sizeof(funcionario->email), "%s",
                 campos[4]);
    }
}

int funcionario_listar(Funcionario *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FUNCIONARIOS) != 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < lista.qtd && total < maximo; i++) {
        preencher(lista.itens[i], &saida[total]);
        total++;
    }
    lista_liberar(&lista);
    return total;
}

int funcionario_buscar_id(int id, Funcionario *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FUNCIONARIOS) != 0) {
        return 0;
    }
    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], saida);
        if (saida->id == id) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int funcionario_buscar_cpf(const char *cpf, Funcionario *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FUNCIONARIOS) != 0) {
        return 0;
    }
    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], saida);
        if (texto_igual(saida->cpf, cpf)) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

static int validar_campos(const char *nome, const char *cpf,
                          const char *telefone, const char *email, char *erro,
                          size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do funcionario e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome do funcionario e muito longo.");
        return -1;
    }
    if (texto_vazio(cpf)) {
        snprintf(erro, tam_erro, "O CPF do funcionario e obrigatorio.");
        return -1;
    }
    if (strlen(cpf) >= MAX_CPF) {
        snprintf(erro, tam_erro, "O CPF do funcionario e muito longo.");
        return -1;
    }
    if (telefone != NULL && strlen(telefone) >= MAX_TELEFONE) {
        snprintf(erro, tam_erro, "O telefone do funcionario e muito longo.");
        return -1;
    }
    if (email != NULL && strlen(email) >= MAX_EMAIL) {
        snprintf(erro, tam_erro, "O email do funcionario e muito longo.");
        return -1;
    }
    return 0;
}

int funcionario_criar(const char *nome, const char *cpf, const char *telefone,
                      const char *email, int *novo_id, char *erro,
                      size_t tam_erro) {
    if (validar_campos(nome, cpf, telefone, email, erro, tam_erro) != 0) {
        return -1;
    }

    Funcionario existente;
    if (funcionario_buscar_cpf(cpf, &existente)) {
        snprintf(erro, tam_erro,
                 "Ja existe um funcionario com esse CPF (id %d).",
                 existente.id);
        return -1;
    }

    int id = proximo_id(ARQ_FUNCIONARIOS);
    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s|%s|%s", id, nome, cpf,
             (telefone == NULL) ? "" : telefone,
             (email == NULL) ? "" : email);
    if (arquivo_append(ARQ_FUNCIONARIOS, linha) != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao gravar o funcionario no arquivo de dados.");
        return -1;
    }
    if (novo_id != NULL) {
        *novo_id = id;
    }
    return 0;
}

int funcionario_atualizar(int id, const char *nome, const char *cpf,
                          const char *telefone, const char *email, char *erro,
                          size_t tam_erro) {
    if (validar_campos(nome, cpf, telefone, email, erro, tam_erro) != 0) {
        return -1;
    }

    Funcionario duplicado;
    if (funcionario_buscar_cpf(cpf, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro,
                 "Ja existe outro funcionario com esse CPF (id %d).",
                 duplicado.id);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FUNCIONARIOS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de funcionarios.");
        return -1;
    }

    int indice = -1;
    Funcionario atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Funcionario id %d nao encontrado.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s|%s|%s", id, nome, cpf,
             (telefone == NULL) ? "" : telefone,
             (email == NULL) ? "" : email);
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado = (lista.itens[indice] == NULL)
                        ? -1
                        : lista_salvar(&lista, ARQ_FUNCIONARIOS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao salvar a atualizacao do funcionario.");
        return -1;
    }
    return 0;
}

int funcionario_possui_locacoes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
        return 0;
    }
    int achou = 0;
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    for (int i = 0; i < lista.qtd; i++) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n >= 3 && atoi(campos[2]) == id) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int funcionario_excluir(int id, char *erro, size_t tam_erro) {
    Funcionario funcionario;
    if (!funcionario_buscar_id(id, &funcionario)) {
        snprintf(erro, tam_erro, "Funcionario id %d nao encontrado.", id);
        return -1;
    }
    if (funcionario_possui_locacoes(id)) {
        snprintf(erro, tam_erro,
                 "O funcionario possui locacoes e nao pode ser excluido.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FUNCIONARIOS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de funcionarios.");
        return -1;
    }
    int indice = -1;
    Funcionario atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice >= 0) {
        lista_remover(&lista, indice);
    }
    int resultado = lista_salvar(&lista, ARQ_FUNCIONARIOS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao do funcionario.");
        return -1;
    }
    return 0;
}
