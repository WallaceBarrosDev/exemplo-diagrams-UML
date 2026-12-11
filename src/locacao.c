#include "locacao.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "filme.h"
#include "funcionario.h"
#include "persistencia.h"
#include "socio.h"
#include "util.h"

static void preencher_locacao(const char *linha, Locacao *locacao) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    locacao->id = (n > 0) ? atoi(campos[0]) : 0;
    locacao->socio_id = (n > 1) ? atoi(campos[1]) : 0;
    locacao->funcionario_id = (n > 2) ? atoi(campos[2]) : 0;
    locacao->data_locacao[0] = '\0';
    locacao->data_prevista[0] = '\0';
    locacao->status[0] = '\0';
    if (n > 3) {
        snprintf(locacao->data_locacao, sizeof(locacao->data_locacao), "%s", campos[3]);
    }
    if (n > 4) {
        snprintf(locacao->data_prevista, sizeof(locacao->data_prevista), "%s", campos[4]);
    }
    if (n > 5) {
        snprintf(locacao->status, sizeof(locacao->status), "%s", campos[5]);
    }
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

int locacao_listar(Locacao *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < lista.qtd && total < maximo; i++) {
        preencher_locacao(lista.itens[i], &saida[total]);
        total++;
    }
    lista_liberar(&lista);
    return total;
}

int locacao_buscar_id(int id, Locacao *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
        return 0;
    }
    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher_locacao(lista.itens[i], saida);
        if (saida->id == id) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int locacao_listar_itens(int locacao_id, ItemLocacao *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_ITENS) != 0) {
        return 0;
    }
    int total = 0;
    ItemLocacao item;
    for (int i = 0; i < lista.qtd && total < maximo; i++) {
        preencher_item(lista.itens[i], &item);
        if (item.locacao_id == locacao_id) {
            saida[total++] = item;
        }
    }
    lista_liberar(&lista);
    return total;
}

int locacao_contabiliza_status(const char *status) {
    /* Locacoes canceladas nao entram no relatorio. */
    return !texto_igual(status, "Cancelada");
}

/* Copia todas as linhas de origem para destino (sem liberar origem). */
static int copiar_lista(const Lista *origem, Lista *destino) {
    lista_init(destino);
    for (int i = 0; i < origem->qtd; i++) {
        if (lista_adicionar(destino, origem->itens[i]) != 0) {
            lista_liberar(destino);
            return -1;
        }
    }
    return 0;
}

/*
 * Constroi em "novo" a lista de filmes com os deltas aplicados e mantem em
 * "antigo" a lista original, para permitir rollback. Retorna 0 em sucesso.
 */
static int preparar_estoque(const int *filme_ids, const int *deltas, int total,
                            Lista *antigo, Lista *novo,
                            char *erro, size_t tam_erro) {
    if (lista_carregar(antigo, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de filmes.");
        return -1;
    }
    lista_init(novo);

    for (int i = 0; i < antigo->qtd; i++) {
        char copia[MAX_LINHA];
        char *campos[MAX_CAMPOS];
        snprintf(copia, sizeof(copia), "%s", antigo->itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);

        int id = (n > 0) ? atoi(campos[0]) : 0;
        int delta = 0;
        for (int k = 0; k < total; k++) {
            if (filme_ids[k] == id) {
                delta += deltas[k];
            }
        }

        if (delta == 0) {
            if (lista_adicionar(novo, antigo->itens[i]) != 0) {
                lista_liberar(antigo);
                lista_liberar(novo);
                snprintf(erro, tam_erro, "Memoria insuficiente.");
                return -1;
            }
            continue;
        }

        int qtd_total = (n > 3) ? atoi(campos[3]) : 0;
        int qtd_disp = (n > 4) ? atoi(campos[4]) : 0;
        int ativo = (n > 5) ? atoi(campos[5]) : 1;
        int nova_disp = qtd_disp + delta;

        if (nova_disp < 0 || nova_disp > qtd_total) {
            lista_liberar(antigo);
            lista_liberar(novo);
            snprintf(erro, tam_erro,
                     "Estoque inconsistente para o filme id %d (disponivel %d, delta %d).",
                     id, qtd_disp, delta);
            return -1;
        }

        char linha[MAX_LINHA];
        snprintf(linha, sizeof(linha), "%d|%s|%d|%d|%d|%d",
                 id, (n > 1) ? campos[1] : "", (n > 2) ? atoi(campos[2]) : 0,
                 qtd_total, nova_disp, ativo);
        if (lista_adicionar(novo, linha) != 0) {
            lista_liberar(antigo);
            lista_liberar(novo);
            snprintf(erro, tam_erro, "Memoria insuficiente.");
            return -1;
        }
    }

    /* Confirma que todos os filmes solicitados existem. */
    for (int k = 0; k < total; k++) {
        int encontrado = 0;
        for (int i = 0; i < antigo->qtd && !encontrado; i++) {
            char copia[MAX_LINHA];
            char *campos[MAX_CAMPOS];
            snprintf(copia, sizeof(copia), "%s", antigo->itens[i]);
            int n = separar(copia, '|', campos, MAX_CAMPOS);
            if (n > 0 && atoi(campos[0]) == filme_ids[k]) {
                encontrado = 1;
            }
        }
        if (!encontrado) {
            lista_liberar(antigo);
            lista_liberar(novo);
            snprintf(erro, tam_erro, "Filme id %d nao encontrado.", filme_ids[k]);
            return -1;
        }
    }

    return 0;
}

static int salvar_estoque(const Lista *novo, const Lista *antigo,
                          char *erro, size_t tam_erro) {
    if (lista_salvar(novo, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao atualizar o estoque dos filmes.");
        return -1;
    }
    (void)antigo;
    return 0;
}

static int atualizar_status(int id, const char *novo_status,
                            char *erro, size_t tam_erro) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de locacoes.");
        return -1;
    }

    int indice = -1;
    Locacao atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher_locacao(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Locacao id %d nao encontrada.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    snprintf(linha, sizeof(linha), "%d|%d|%d|%s|%s|%s",
             atual.id, atual.socio_id, atual.funcionario_id,
             atual.data_locacao, atual.data_prevista, novo_status);
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado = (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_LOCACOES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar o novo status da locacao.");
        return -1;
    }
    return 0;
}

int locacao_realizar(int socio_id, int funcionario_id,
                     const int *filme_ids, const int *quantidades, int total,
                     const char *data_prevista,
                     int *novo_id, char *erro, size_t tam_erro) {
    if (total <= 0) {
        snprintf(erro, tam_erro, "A locacao deve conter pelo menos um filme.");
        return -1;
    }
    if (total > MAX_RELACOES) {
        snprintf(erro, tam_erro, "A locacao excede o limite de %d filmes.",
                 MAX_RELACOES);
        return -1;
    }

    Socio socio;
    if (!socio_buscar_id(socio_id, &socio)) {
        snprintf(erro, tam_erro, "Socio id %d nao encontrado.", socio_id);
        return -1;
    }
    if (!socio.ativo) {
        snprintf(erro, tam_erro, "O socio esta inativo e nao pode realizar locacoes.");
        return -1;
    }
    if (socio.bloqueado) {
        snprintf(erro, tam_erro, "O socio esta bloqueado e nao pode realizar locacoes.");
        return -1;
    }

    Funcionario funcionario;
    if (!funcionario_buscar_id(funcionario_id, &funcionario)) {
        snprintf(erro, tam_erro, "Funcionario id %d nao encontrado.", funcionario_id);
        return -1;
    }

    char hoje[MAX_DATA];
    data_hoje(hoje);
    if (texto_vazio(data_prevista) || !data_valida(data_prevista)) {
        snprintf(erro, tam_erro, "Informe uma data de devolucao valida (AAAA-MM-DD).");
        return -1;
    }
    if (strcmp(data_prevista, hoje) < 0) {
        snprintf(erro, tam_erro,
                 "A data prevista de devolucao nao pode ser anterior a data atual.");
        return -1;
    }

    int deltas[MAX_RELACOES];
    for (int i = 0; i < total; i++) {
        if (quantidades[i] <= 0) {
            snprintf(erro, tam_erro, "A quantidade deve ser maior que zero.");
            return -1;
        }
        for (int j = 0; j < i; j++) {
            if (filme_ids[j] == filme_ids[i]) {
                snprintf(erro, tam_erro,
                         "O filme id %d foi informado mais de uma vez.", filme_ids[i]);
                return -1;
            }
        }

        Filme filme;
        if (!filme_buscar_id(filme_ids[i], &filme)) {
            snprintf(erro, tam_erro, "Filme id %d nao encontrado.", filme_ids[i]);
            return -1;
        }
        if (!filme.ativo) {
            snprintf(erro, tam_erro, "O filme \"%s\" esta inativo.", filme.titulo);
            return -1;
        }
        if (filme.quantidade_disponivel < quantidades[i]) {
            snprintf(erro, tam_erro,
                     "O filme \"%s\" nao possui %d copia(s) disponivel(is).",
                     filme.titulo, quantidades[i]);
            return -1;
        }
        deltas[i] = -quantidades[i];
    }

    Lista antigo_filmes;
    Lista novo_filmes;
    if (preparar_estoque(filme_ids, deltas, total, &antigo_filmes, &novo_filmes,
                         erro, tam_erro) != 0) {
        return -1;
    }

    if (salvar_estoque(&novo_filmes, &antigo_filmes, erro, tam_erro) != 0) {
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        return -1;
    }

    /* Monta a locacao e os itens. */
    int id_locacao = proximo_id(ARQ_LOCACOES);
    int id_item = proximo_id(ARQ_ITENS);

    Locacao locacao;
    locacao.id = id_locacao;
    locacao.socio_id = socio_id;
    locacao.funcionario_id = funcionario_id;
    snprintf(locacao.data_locacao, sizeof(locacao.data_locacao), "%s", hoje);
    snprintf(locacao.data_prevista, sizeof(locacao.data_prevista), "%s", data_prevista);
    snprintf(locacao.status, sizeof(locacao.status), "%s", "EmAndamento");

    char linha_locacao[MAX_LINHA];
    snprintf(linha_locacao, sizeof(linha_locacao), "%d|%d|%d|%s|%s|%s",
             locacao.id, locacao.socio_id, locacao.funcionario_id,
             locacao.data_locacao, locacao.data_prevista, locacao.status);

    Lista locacoes_antigas;
    Lista locacoes_novas;
    if (lista_carregar(&locacoes_antigas, ARQ_LOCACOES) != 0 ||
        copiar_lista(&locacoes_antigas, &locacoes_novas) != 0) {
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        lista_liberar(&locacoes_antigas);
        snprintf(erro, tam_erro, "Falha ao preparar o registro da locacao.");
        return -1;
    }
    if (lista_adicionar(&locacoes_novas, linha_locacao) != 0) {
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        lista_liberar(&locacoes_antigas);
        lista_liberar(&locacoes_novas);
        snprintf(erro, tam_erro, "Memoria insuficiente.");
        return -1;
    }

    if (lista_salvar(&locacoes_novas, ARQ_LOCACOES) != 0) {
        /* Rollback do estoque. */
        (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        lista_liberar(&locacoes_antigas);
        lista_liberar(&locacoes_novas);
        snprintf(erro, tam_erro, "Falha ao registrar a locacao.");
        return -1;
    }

    Lista itens_antigos;
    Lista itens_novos;
    if (lista_carregar(&itens_antigos, ARQ_ITENS) != 0 ||
        copiar_lista(&itens_antigos, &itens_novos) != 0) {
        (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
        (void)lista_salvar(&locacoes_antigas, ARQ_LOCACOES);
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        lista_liberar(&locacoes_antigas);
        lista_liberar(&locacoes_novas);
        lista_liberar(&itens_antigos);
        snprintf(erro, tam_erro, "Falha ao preparar os itens da locacao.");
        return -1;
    }

    for (int i = 0; i < total; i++) {
        char linha_item[MAX_LINHA];
        snprintf(linha_item, sizeof(linha_item), "%d|%d|%d|%d",
                 id_item + i, id_locacao, filme_ids[i], quantidades[i]);
        if (lista_adicionar(&itens_novos, linha_item) != 0) {
            (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
            (void)lista_salvar(&locacoes_antigas, ARQ_LOCACOES);
            lista_liberar(&antigo_filmes);
            lista_liberar(&novo_filmes);
            lista_liberar(&locacoes_antigas);
            lista_liberar(&locacoes_novas);
            lista_liberar(&itens_antigos);
            lista_liberar(&itens_novos);
            snprintf(erro, tam_erro, "Memoria insuficiente.");
            return -1;
        }
    }

    if (lista_salvar(&itens_novos, ARQ_ITENS) != 0) {
        (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
        (void)lista_salvar(&locacoes_antigas, ARQ_LOCACOES);
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        lista_liberar(&locacoes_antigas);
        lista_liberar(&locacoes_novas);
        lista_liberar(&itens_antigos);
        lista_liberar(&itens_novos);
        snprintf(erro, tam_erro, "Falha ao registrar os itens da locacao.");
        return -1;
    }

    lista_liberar(&antigo_filmes);
    lista_liberar(&novo_filmes);
    lista_liberar(&locacoes_antigas);
    lista_liberar(&locacoes_novas);
    lista_liberar(&itens_antigos);
    lista_liberar(&itens_novos);

    if (novo_id != NULL) {
        *novo_id = id_locacao;
    }
    return 0;
}

int locacao_finalizar(int id, char *erro, size_t tam_erro) {
    Locacao locacao;
    if (!locacao_buscar_id(id, &locacao)) {
        snprintf(erro, tam_erro, "Locacao id %d nao encontrada.", id);
        return -1;
    }
    if (texto_igual(locacao.status, "Finalizada")) {
        snprintf(erro, tam_erro, "A locacao ja esta finalizada.");
        return -1;
    }
    if (texto_igual(locacao.status, "Cancelada")) {
        snprintf(erro, tam_erro, "Locacao cancelada nao pode ser finalizada.");
        return -1;
    }
    if (!texto_igual(locacao.status, "EmAndamento") &&
        !texto_igual(locacao.status, "Confirmada")) {
        snprintf(erro, tam_erro,
                 "O status atual (\"%s\") nao permite registrar a devolucao.",
                 locacao.status);
        return -1;
    }

    ItemLocacao itens[MAX_RELACOES];
    int n = locacao_listar_itens(id, itens, MAX_RELACOES);
    if (n <= 0) {
        snprintf(erro, tam_erro, "A locacao nao possui itens registrados.");
        return -1;
    }

    int ids[MAX_RELACOES];
    int deltas[MAX_RELACOES];
    for (int i = 0; i < n; i++) {
        ids[i] = itens[i].filme_id;
        deltas[i] = itens[i].quantidade;
    }

    Lista antigo_filmes;
    Lista novo_filmes;
    if (preparar_estoque(ids, deltas, n, &antigo_filmes, &novo_filmes,
                         erro, tam_erro) != 0) {
        return -1;
    }
    if (lista_salvar(&novo_filmes, ARQ_FILMES) != 0) {
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        snprintf(erro, tam_erro, "Falha ao repor o estoque dos filmes.");
        return -1;
    }
    if (atualizar_status(id, "Finalizada", erro, tam_erro) != 0) {
        (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
        return -1;
    }

    lista_liberar(&antigo_filmes);
    lista_liberar(&novo_filmes);
    return 0;
}

int locacao_cancelar(int id, char *erro, size_t tam_erro) {
    Locacao locacao;
    if (!locacao_buscar_id(id, &locacao)) {
        snprintf(erro, tam_erro, "Locacao id %d nao encontrada.", id);
        return -1;
    }
    if (texto_igual(locacao.status, "Cancelada")) {
        snprintf(erro, tam_erro, "A locacao ja esta cancelada.");
        return -1;
    }
    if (texto_igual(locacao.status, "Finalizada")) {
        snprintf(erro, tam_erro, "Locacao finalizada nao pode ser cancelada.");
        return -1;
    }
    if (!texto_igual(locacao.status, "EmAndamento") &&
        !texto_igual(locacao.status, "Confirmada")) {
        snprintf(erro, tam_erro,
                 "O status atual (\"%s\") nao permite cancelamento.",
                 locacao.status);
        return -1;
    }

    ItemLocacao itens[MAX_RELACOES];
    int n = locacao_listar_itens(id, itens, MAX_RELACOES);

    if (n > 0) {
        int ids[MAX_RELACOES];
        int deltas[MAX_RELACOES];
        for (int i = 0; i < n; i++) {
            ids[i] = itens[i].filme_id;
            deltas[i] = itens[i].quantidade;
        }

        Lista antigo_filmes;
        Lista novo_filmes;
        if (preparar_estoque(ids, deltas, n, &antigo_filmes, &novo_filmes,
                             erro, tam_erro) != 0) {
            return -1;
        }
        if (lista_salvar(&novo_filmes, ARQ_FILMES) != 0) {
            lista_liberar(&antigo_filmes);
            lista_liberar(&novo_filmes);
            snprintf(erro, tam_erro, "Falha ao repor o estoque dos filmes.");
            return -1;
        }
        if (atualizar_status(id, "Cancelada", erro, tam_erro) != 0) {
            (void)lista_salvar(&antigo_filmes, ARQ_FILMES);
            lista_liberar(&antigo_filmes);
            lista_liberar(&novo_filmes);
            return -1;
        }
        lista_liberar(&antigo_filmes);
        lista_liberar(&novo_filmes);
    } else {
        if (atualizar_status(id, "Cancelada", erro, tam_erro) != 0) {
            return -1;
        }
    }

    return 0;
}
