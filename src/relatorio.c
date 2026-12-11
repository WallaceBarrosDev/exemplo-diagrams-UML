#include "relatorio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "filme.h"
#include "locacao.h"
#include "persistencia.h"
#include "util.h"

static int comparar_linhas(const void *a, const void *b) {
    const LinhaRelatorio *la = (const LinhaRelatorio *)a;
    const LinhaRelatorio *lb = (const LinhaRelatorio *)b;
    if (la->quantidade_locacoes != lb->quantidade_locacoes) {
        return lb->quantidade_locacoes - la->quantidade_locacoes;
    }
    return strcmp(la->titulo, lb->titulo);
}

static void preencher_item(const char *linha, ItemLocacao *item) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    item->id = (n > 0) ? atoi(campos[0]) : 0;
    item->locacao_id = (n > 1) ? atoi(campos[1]) : 0;
    item->filme_id = (n > 2) ? atoi(campos[2]) : 0;
    item->quantidade = (n > 3) ? atoi(campos[3]) : 0;
}

int relatorio_filmes_mais_locados(LinhaRelatorio *saida, int maximo,
                                  char *erro, size_t tam_erro) {
    Locacao locacoes[MAX_REGISTROS];
    int total_locacoes = locacao_listar(locacoes, MAX_REGISTROS);

    Lista itens;
    if (lista_carregar(&itens, ARQ_ITENS) != 0) {
        snprintf(erro, tam_erro, "Falha ao consultar os registros de locacoes.");
        return -1;
    }

    int ids[MAX_REGISTROS];
    int contagens[MAX_REGISTROS];
    int total = 0;

    for (int i = 0; i < itens.qtd; i++) {
        ItemLocacao item;
        preencher_item(itens.itens[i], &item);
        if (item.quantidade <= 0) {
            continue;
        }

        int contabiliza = 0;
        for (int j = 0; j < total_locacoes; j++) {
            if (locacoes[j].id == item.locacao_id) {
                contabiliza = locacao_contabiliza_status(locacoes[j].status);
                break;
            }
        }
        if (!contabiliza) {
            continue;
        }

        int indice = -1;
        for (int k = 0; k < total; k++) {
            if (ids[k] == item.filme_id) {
                indice = k;
                break;
            }
        }
        if (indice < 0) {
            if (total >= MAX_REGISTROS) {
                continue;
            }
            ids[total] = item.filme_id;
            contagens[total] = item.quantidade;
            total++;
        } else {
            contagens[indice] += item.quantidade;
        }
    }

    lista_liberar(&itens);

    int preenchidos = 0;
    for (int i = 0; i < total && preenchidos < maximo; i++) {
        Filme filme;
        if (!filme_buscar_id(ids[i], &filme)) {
            continue;
        }
        saida[preenchidos].filme_id = ids[i];
        snprintf(saida[preenchidos].titulo, sizeof(saida[preenchidos].titulo),
                 "%s", filme.titulo);
        saida[preenchidos].quantidade_locacoes = contagens[i];
        preenchidos++;
    }

    if (preenchidos > 1) {
        qsort(saida, (size_t)preenchidos, sizeof(LinhaRelatorio), comparar_linhas);
    }
    return preenchidos;
}

int relatorio_exportar(const char *caminho, char *erro, size_t tam_erro) {
    LinhaRelatorio linhas[MAX_REGISTROS];
    int total = relatorio_filmes_mais_locados(linhas, MAX_REGISTROS, erro, tam_erro);
    if (total < 0) {
        return -1;
    }
    if (total == 0) {
        snprintf(erro, tam_erro, "Nao existem locacoes para gerar o relatorio.");
        return -1;
    }

    FILE *fp = fopen(caminho, "w");
    if (fp == NULL) {
        snprintf(erro, tam_erro, "Nao foi possivel criar o arquivo \"%s\".", caminho);
        return -1;
    }

    char hoje[MAX_DATA];
    data_hoje(hoje);

    int ok = 1;
    if (fprintf(fp, "RELATORIO DE FILMES MAIS LOCADOS\n") < 0 ||
        fprintf(fp, "Gerado em: %s\n", hoje) < 0 ||
        fprintf(fp, "--------------------------------------------------------------\n") < 0 ||
        fprintf(fp, "%-4s | %-40s | %s\n", "Pos", "Filme", "Locacoes") < 0 ||
        fprintf(fp, "--------------------------------------------------------------\n") < 0) {
        ok = 0;
    }

    for (int i = 0; i < total && ok; i++) {
        if (fprintf(fp, "%-4d | %-40.40s | %d\n",
                    i + 1, linhas[i].titulo, linhas[i].quantidade_locacoes) < 0) {
            ok = 0;
        }
    }
    if (ok) {
        fprintf(fp, "--------------------------------------------------------------\n");
        fprintf(fp, "Total de filmes distintos: %d\n", total);
    }

    if (fclose(fp) != 0) {
        ok = 0;
    }
    if (!ok) {
        snprintf(erro, tam_erro, "Falha ao gravar o arquivo do relatorio.");
        return -1;
    }
    return 0;
}
