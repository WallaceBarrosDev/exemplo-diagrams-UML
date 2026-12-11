#include "categoria.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Categoria *categoria) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    categoria->id = (n > 0) ? atoi(campos[0]) : 0;
    categoria->nome[0] = '\0';
    categoria->descricao[0] = '\0';
    if (n > 1) {
        snprintf(categoria->nome, sizeof(categoria->nome), "%s", campos[1]);
    }
    if (n > 2) {
        snprintf(categoria->descricao, sizeof(categoria->descricao), "%s",
                 campos[2]);
    }
}

int categoria_listar(Categoria *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_CATEGORIAS) != 0) {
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

int categoria_buscar_id(int id, Categoria *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_CATEGORIAS) != 0) {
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

int categoria_buscar_nome(const char *nome, Categoria *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_CATEGORIAS) != 0) {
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

int categoria_criar(const char *nome, const char *descricao, int *novo_id,
                    char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome da categoria e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome da categoria e muito longo.");
        return -1;
    }
    if (descricao != NULL && strlen(descricao) >= MAX_DESC) {
        snprintf(erro, tam_erro, "A descricao da categoria e muito longa.");
        return -1;
    }

    Categoria existente;
    if (categoria_buscar_nome(nome, &existente)) {
        snprintf(erro, tam_erro, "Ja existe uma categoria com esse nome (id %d).",
                 existente.id);
        return -1;
    }

    int id = proximo_id(ARQ_CATEGORIAS);
    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (descricao == NULL) ? "" : descricao);
    if (arquivo_append(ARQ_CATEGORIAS, linha) != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao gravar a categoria no arquivo de dados.");
        return -1;
    }
    if (novo_id != NULL) {
        *novo_id = id;
    }
    return 0;
}

int categoria_atualizar(int id, const char *nome, const char *descricao,
                        char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome da categoria e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome da categoria e muito longo.");
        return -1;
    }
    if (descricao != NULL && strlen(descricao) >= MAX_DESC) {
        snprintf(erro, tam_erro, "A descricao da categoria e muito longa.");
        return -1;
    }

    Categoria duplicado;
    if (categoria_buscar_nome(nome, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro,
                 "Ja existe outra categoria com esse nome (id %d).",
                 duplicado.id);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_CATEGORIAS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de categorias.");
        return -1;
    }

    int indice = -1;
    Categoria atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Categoria id %d nao encontrada.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (descricao == NULL) ? "" : descricao);
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado =
        (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_CATEGORIAS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a atualizacao da categoria.");
        return -1;
    }
    return 0;
}

int categoria_possui_filmes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FILME_CATEGORIA) != 0) {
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

int categoria_excluir(int id, char *erro, size_t tam_erro) {
    Categoria categoria;
    if (!categoria_buscar_id(id, &categoria)) {
        snprintf(erro, tam_erro, "Categoria id %d nao encontrada.", id);
        return -1;
    }
    if (categoria_possui_filmes(id)) {
        snprintf(erro, tam_erro,
                 "A categoria esta associada a filmes e nao pode ser excluida.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_CATEGORIAS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de categorias.");
        return -1;
    }
    int indice = -1;
    Categoria atual;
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
    int resultado = lista_salvar(&lista, ARQ_CATEGORIAS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao da categoria.");
        return -1;
    }
    return 0;
}
