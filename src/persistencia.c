#define _POSIX_C_SOURCE 200809L

#include "persistencia.h"
#include "util.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

void lista_init(Lista *lista) {
    lista->itens = NULL;
    lista->qtd = 0;
    lista->cap = 0;
}

void lista_liberar(Lista *lista) {
    if (lista == NULL) {
        return;
    }
    for (int i = 0; i < lista->qtd; i++) {
        free(lista->itens[i]);
    }
    free(lista->itens);
    lista->itens = NULL;
    lista->qtd = 0;
    lista->cap = 0;
}

int lista_adicionar(Lista *lista, const char *linha) {
    if (lista->qtd == lista->cap) {
        int nova_cap = (lista->cap == 0) ? 16 : lista->cap * 2;
        char **novos = realloc(lista->itens, (size_t)nova_cap * sizeof(char *));
        if (novos == NULL) {
            return -1;
        }
        lista->itens = novos;
        lista->cap = nova_cap;
    }
    lista->itens[lista->qtd] = duplicar(linha);
    if (lista->itens[lista->qtd] == NULL) {
        return -1;
    }
    lista->qtd++;
    return 0;
}

void lista_remover(Lista *lista, int indice) {
    if (indice < 0 || indice >= lista->qtd) {
        return;
    }
    free(lista->itens[indice]);
    for (int i = indice; i < lista->qtd - 1; i++) {
        lista->itens[i] = lista->itens[i + 1];
    }
    lista->qtd--;
}

int lista_vazia(const Lista *lista) {
    return lista->qtd == 0;
}

int lista_carregar(Lista *lista, const char *arquivo) {
    lista_init(lista);
    FILE *fp = fopen(arquivo, "r");
    if (fp == NULL) {
        /* Arquivo ainda nao criado: lista vazia nao e erro. */
        return 0;
    }

    char buffer[MAX_LINHA];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        remover_quebra(buffer);
        if (buffer[0] == '\0') {
            continue;
        }
        if (lista_adicionar(lista, buffer) != 0) {
            fclose(fp);
            lista_liberar(lista);
            return -1;
        }
    }
    fclose(fp);
    return 0;
}

int lista_salvar(const Lista *lista, const char *arquivo) {
    FILE *fp = fopen(arquivo, "w");
    if (fp == NULL) {
        return -1;
    }
    for (int i = 0; i < lista->qtd; i++) {
        if (fprintf(fp, "%s\n", lista->itens[i]) < 0) {
            fclose(fp);
            return -1;
        }
    }
    if (fclose(fp) != 0) {
        return -1;
    }
    return 0;
}

int arquivo_append(const char *arquivo, const char *linha) {
    FILE *fp = fopen(arquivo, "a");
    if (fp == NULL) {
        return -1;
    }
    int ok = (fprintf(fp, "%s\n", linha) >= 0);
    if (fclose(fp) != 0) {
        ok = 0;
    }
    return ok ? 0 : -1;
}

int proximo_id(const char *arquivo) {
    Lista lista;
    if (lista_carregar(&lista, arquivo) != 0) {
        return 1;
    }

    int maior = 0;
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    for (int i = 0; i < lista.qtd; i++) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n > 0) {
            int id = atoi(campos[0]);
            if (id > maior) {
                maior = id;
            }
        }
    }
    lista_liberar(&lista);
    return maior + 1;
}

int separar(char *linha, char separador, char *campos[], int maximo) {
    int qtd = 0;
    if (maximo <= 0) {
        return 0;
    }
    campos[qtd++] = linha;
    for (char *p = linha; *p != '\0' && qtd < maximo; p++) {
        if (*p == separador) {
            *p = '\0';
            campos[qtd++] = p + 1;
        }
    }
    return qtd;
}

char *duplicar(const char *texto) {
    size_t tamanho = strlen(texto) + 1;
    char *copia = malloc(tamanho);
    if (copia != NULL) {
        memcpy(copia, texto, tamanho);
    }
    return copia;
}

void sanitizar(char *texto) {
    for (char *p = texto; *p != '\0'; p++) {
        if (*p == '|' || *p == '\n' || *p == '\r') {
            *p = ' ';
        }
    }
}

int dados_inicializar(void) {
    if (mkdir(DIR_DADOS, 0777) == 0) {
        return 0;
    }
    if (errno == EEXIST) {
        return 0;
    }
    return -1;
}
