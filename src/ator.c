#include "ator.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Ator *ator) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    ator->id = (n > 0) ? atoi(campos[0]) : 0;
    ator->nome[0] = '\0';
    ator->data_nascimento[0] = '\0';
    if (n > 1) {
        snprintf(ator->nome, sizeof(ator->nome), "%s", campos[1]);
    }
    if (n > 2) {
        snprintf(ator->data_nascimento, sizeof(ator->data_nascimento), "%s",
                 campos[2]);
    }
}

int ator_listar(Ator *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_ATORES) != 0) {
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

int ator_buscar_id(int id, Ator *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_ATORES) != 0) {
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

int ator_buscar_nome(const char *nome, Ator *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_ATORES) != 0) {
        return 0;
    }
    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], saida);
        if (texto_igual(saida->nome, nome)) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int ator_criar(const char *nome, const char *data_nascimento, int *novo_id,
               char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do ator e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome do ator e muito longo.");
        return -1;
    }
    if (data_nascimento != NULL && !texto_vazio(data_nascimento)) {
        if (strlen(data_nascimento) >= MAX_DATA ||
            !data_valida(data_nascimento)) {
            snprintf(erro, tam_erro, "Data de nascimento invalida.");
            return -1;
        }
    }

    Ator existente;
    if (ator_buscar_nome(nome, &existente)) {
        snprintf(erro, tam_erro, "Ja existe um ator com esse nome (id %d).",
                 existente.id);
        return -1;
    }

    int id = proximo_id(ARQ_ATORES);
    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (data_nascimento == NULL) ? "" : data_nascimento);
    if (arquivo_append(ARQ_ATORES, linha) != 0) {
        snprintf(erro, tam_erro, "Falha ao gravar o ator no arquivo de dados.");
        return -1;
    }
    if (novo_id != NULL) {
        *novo_id = id;
    }
    return 0;
}

int ator_atualizar(int id, const char *nome, const char *data_nascimento,
                   char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do ator e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome do ator e muito longo.");
        return -1;
    }
    if (data_nascimento != NULL && !texto_vazio(data_nascimento)) {
        if (strlen(data_nascimento) >= MAX_DATA ||
            !data_valida(data_nascimento)) {
            snprintf(erro, tam_erro, "Data de nascimento invalida.");
            return -1;
        }
    }

    Ator duplicado;
    if (ator_buscar_nome(nome, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro, "Ja existe outro ator com esse nome (id %d).",
                 duplicado.id);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_ATORES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de atores.");
        return -1;
    }

    int indice = -1;
    Ator atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Ator id %d nao encontrado.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (data_nascimento == NULL) ? "" : data_nascimento);
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado =
        (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_ATORES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a atualizacao do ator.");
        return -1;
    }
    return 0;
}

int ator_possui_filmes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FILME_ATOR) != 0) {
        return 0;
    }
    int achou = 0;
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    for (int i = 0; i < lista.qtd; i++) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n >= 2 && atoi(campos[1]) == id) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int ator_excluir(int id, char *erro, size_t tam_erro) {
    Ator ator;
    if (!ator_buscar_id(id, &ator)) {
        snprintf(erro, tam_erro, "Ator id %d nao encontrado.", id);
        return -1;
    }
    if (ator_possui_filmes(id)) {
        snprintf(erro, tam_erro,
                 "O ator esta associado a filmes e nao pode ser excluido.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_ATORES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de atores.");
        return -1;
    }
    int indice = -1;
    Ator atual;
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
    int resultado = lista_salvar(&lista, ARQ_ATORES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao do ator.");
        return -1;
    }
    return 0;
}
