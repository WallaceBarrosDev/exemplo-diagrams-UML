#include "genero.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Genero *genero) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    genero->id = (n > 0) ? atoi(campos[0]) : 0;
    genero->nome[0] = '\0';
    genero->descricao[0] = '\0';
    if (n > 1) {
        snprintf(genero->nome, sizeof(genero->nome), "%s", campos[1]);
    }
    if (n > 2) {
        snprintf(genero->descricao, sizeof(genero->descricao), "%s", campos[2]);
    }
}

int genero_listar(Genero *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_GENEROS) != 0) {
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

int genero_buscar_id(int id, Genero *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_GENEROS) != 0) {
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

int genero_buscar_nome(const char *nome, Genero *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_GENEROS) != 0) {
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

int genero_criar(const char *nome, const char *descricao, int *novo_id,
                 char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do genero e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome do genero e muito longo.");
        return -1;
    }

    Genero existente;
    if (genero_buscar_nome(nome, &existente)) {
        snprintf(erro, tam_erro, "Ja existe um genero com esse nome (id %d).",
                 existente.id);
        return -1;
    }

    int id = proximo_id(ARQ_GENEROS);
    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (descricao == NULL) ? "" : descricao);
    if (arquivo_append(ARQ_GENEROS, linha) != 0) {
        snprintf(erro, tam_erro, "Falha ao gravar o genero no arquivo de dados.");
        return -1;
    }
    if (novo_id != NULL) {
        *novo_id = id;
    }
    return 0;
}

int genero_atualizar(int id, const char *nome, const char *descricao,
                     char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do genero e obrigatorio.");
        return -1;
    }

    Genero duplicado;
    if (genero_buscar_nome(nome, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro, "Ja existe outro genero com esse nome (id %d).",
                 duplicado.id);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_GENEROS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de generos.");
        return -1;
    }

    int indice = -1;
    Genero atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Genero id %d nao encontrado.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%s|%s", id, nome,
             (descricao == NULL) ? "" : descricao);
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado = (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_GENEROS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a atualizacao do genero.");
        return -1;
    }
    return 0;
}

int genero_possui_filmes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FILME_GENERO) != 0) {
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

int genero_excluir(int id, char *erro, size_t tam_erro) {
    Genero genero;
    if (!genero_buscar_id(id, &genero)) {
        snprintf(erro, tam_erro, "Genero id %d nao encontrado.", id);
        return -1;
    }
    if (genero_possui_filmes(id)) {
        snprintf(erro, tam_erro,
                 "O genero esta associado a filmes e nao pode ser excluido.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_GENEROS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de generos.");
        return -1;
    }
    int indice = -1;
    Genero atual;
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
    int resultado = lista_salvar(&lista, ARQ_GENEROS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao do genero.");
        return -1;
    }
    return 0;
}
