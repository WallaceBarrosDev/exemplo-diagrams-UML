#include "filme.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ator.h"
#include "categoria.h"
#include "genero.h"
#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Filme *filme) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    filme->id = (n > 0) ? atoi(campos[0]) : 0;
    filme->titulo[0] = '\0';
    if (n > 1) {
        snprintf(filme->titulo, sizeof(filme->titulo), "%s", campos[1]);
    }
    filme->ano_lancamento = (n > 2) ? atoi(campos[2]) : 0;
    filme->quantidade_total = (n > 3) ? atoi(campos[3]) : 0;
    filme->quantidade_disponivel = (n > 4) ? atoi(campos[4]) : 0;
    filme->ativo = (n > 5) ? atoi(campos[5]) : 1;
    filme->genero_qtd = 0;
    filme->categoria_qtd = 0;
    filme->ator_qtd = 0;
}

static void montar_linha(const Filme *filme, char *destino, size_t tamanho) {
    snprintf(destino, tamanho, "%d|%s|%d|%d|%d|%d",
             filme->id, filme->titulo, filme->ano_lancamento,
             filme->quantidade_total, filme->quantidade_disponivel,
             filme->ativo);
}

static void anexar_arquivo(const char *arquivo, int filme_id, int *ids, int *qtd) {
    Lista lista;
    if (lista_carregar(&lista, arquivo) != 0) {
        return;
    }

    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    for (int i = 0; i < lista.qtd && *qtd < MAX_RELACOES; i++) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n >= 2 && atoi(campos[0]) == filme_id) {
            ids[*qtd] = atoi(campos[1]);
            (*qtd)++;
        }
    }
    lista_liberar(&lista);
}

static void anexar_relacoes(Filme *filme) {
    filme->genero_qtd = 0;
    filme->categoria_qtd = 0;
    filme->ator_qtd = 0;
    anexar_arquivo(ARQ_FILME_GENERO, filme->id, filme->genero_ids,
                   &filme->genero_qtd);
    anexar_arquivo(ARQ_FILME_CATEGORIA, filme->id, filme->categoria_ids,
                   &filme->categoria_qtd);
    anexar_arquivo(ARQ_FILME_ATOR, filme->id, filme->ator_ids,
                   &filme->ator_qtd);
}

static int gravar_relacoes(int filme_id, const int *ids, int qtd,
                           const char *arquivo) {
    for (int i = 0; i < qtd; i++) {
        char linha[MAX_LINHA];
        snprintf(linha, sizeof(linha), "%d|%d", filme_id, ids[i]);
        if (arquivo_append(arquivo, linha) != 0) {
            return -1;
        }
    }
    return 0;
}

static int remover_relacoes(int filme_id, const char *arquivo) {
    Lista lista;
    if (lista_carregar(&lista, arquivo) != 0) {
        return -1;
    }

    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    int i = 0;
    while (i < lista.qtd) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n >= 1 && atoi(campos[0]) == filme_id) {
            lista_remover(&lista, i);
        } else {
            i++;
        }
    }
    int resultado = lista_salvar(&lista, arquivo);
    lista_liberar(&lista);
    return resultado;
}

static int remover_linha_filme(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        return -1;
    }

    Filme atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            lista_remover(&lista, i);
            break;
        }
    }
    int resultado = lista_salvar(&lista, ARQ_FILMES);
    lista_liberar(&lista);
    return resultado;
}

static int id_repetido(const int *ids, int qtd, int id) {
    for (int i = 0; i < qtd; i++) {
        if (ids[i] == id) {
            return 1;
        }
    }
    return 0;
}

static int validar_generos(const int *generos, int n, int *destino, int *qtd,
                           char *erro, size_t tam_erro) {
    if (n < 0 || n > MAX_RELACOES || (n > 0 && generos == NULL)) {
        snprintf(erro, tam_erro, "Quantidade de generos invalida.");
        return -1;
    }
    *qtd = 0;
    for (int i = 0; i < n; i++) {
        int id = generos[i];
        if (id_repetido(destino, *qtd, id)) {
            snprintf(erro, tam_erro,
                     "O genero id %d foi informado mais de uma vez.", id);
            return -1;
        }
        Genero genero;
        if (!genero_buscar_id(id, &genero)) {
            snprintf(erro, tam_erro, "Genero id %d nao encontrado.", id);
            return -1;
        }
        destino[(*qtd)++] = id;
    }
    return 0;
}

static int validar_categorias(const int *categorias, int n, int *destino,
                              int *qtd, char *erro, size_t tam_erro) {
    if (n < 0 || n > MAX_RELACOES || (n > 0 && categorias == NULL)) {
        snprintf(erro, tam_erro, "Quantidade de categorias invalida.");
        return -1;
    }
    *qtd = 0;
    for (int i = 0; i < n; i++) {
        int id = categorias[i];
        if (id_repetido(destino, *qtd, id)) {
            snprintf(erro, tam_erro,
                     "A categoria id %d foi informada mais de uma vez.", id);
            return -1;
        }
        Categoria categoria;
        if (!categoria_buscar_id(id, &categoria)) {
            snprintf(erro, tam_erro, "Categoria id %d nao encontrada.", id);
            return -1;
        }
        destino[(*qtd)++] = id;
    }
    return 0;
}

static int validar_atores(const int *atores, int n, int *destino, int *qtd,
                          char *erro, size_t tam_erro) {
    if (n < 0 || n > MAX_RELACOES || (n > 0 && atores == NULL)) {
        snprintf(erro, tam_erro, "Quantidade de atores invalida.");
        return -1;
    }
    *qtd = 0;
    for (int i = 0; i < n; i++) {
        int id = atores[i];
        if (id_repetido(destino, *qtd, id)) {
            snprintf(erro, tam_erro,
                     "O ator id %d foi informado mais de uma vez.", id);
            return -1;
        }
        Ator ator;
        if (!ator_buscar_id(id, &ator)) {
            snprintf(erro, tam_erro, "Ator id %d nao encontrado.", id);
            return -1;
        }
        destino[(*qtd)++] = id;
    }
    return 0;
}

int filme_listar(Filme *saida, int maximo) {
    if (saida == NULL || maximo <= 0) {
        return 0;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        return 0;
    }

    int total = 0;
    for (int i = 0; i < lista.qtd && total < maximo; i++) {
        preencher(lista.itens[i], &saida[total]);
        anexar_relacoes(&saida[total]);
        total++;
    }
    lista_liberar(&lista);
    return total;
}

int filme_buscar_id(int id, Filme *saida) {
    if (saida == NULL) {
        return 0;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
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

    if (achou) {
        anexar_relacoes(saida);
    }
    return achou;
}

int filme_buscar_titulo(const char *titulo, Filme *saida) {
    if (saida == NULL || titulo == NULL) {
        return 0;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        return 0;
    }

    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], saida);
        if (texto_igual(saida->titulo, titulo)) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);

    if (achou) {
        anexar_relacoes(saida);
    }
    return achou;
}

int filme_criar(const char *titulo, int ano, int quantidade_total,
                const int *generos, int n_generos,
                const int *categorias, int n_categorias,
                const int *atores, int n_atores,
                int *novo_id, char *erro, size_t tam_erro) {
    if (texto_vazio(titulo)) {
        snprintf(erro, tam_erro, "O titulo do filme e obrigatorio.");
        return -1;
    }
    if (strlen(titulo) >= MAX_TITULO) {
        snprintf(erro, tam_erro, "O titulo do filme e muito longo.");
        return -1;
    }

    Filme existente;
    if (filme_buscar_titulo(titulo, &existente)) {
        snprintf(erro, tam_erro, "Ja existe um filme com esse titulo (id %d).",
                 existente.id);
        return -1;
    }

    if (quantidade_total < 0) {
        snprintf(erro, tam_erro,
                 "A quantidade total nao pode ser negativa.");
        return -1;
    }
    if (ano != 0 && (ano < 1900 || ano > 2100)) {
        snprintf(erro, tam_erro,
                 "O ano de lancamento deve ser 0 ou estar entre 1900 e 2100.");
        return -1;
    }

    Filme novo;
    if (validar_generos(generos, n_generos, novo.genero_ids,
                        &novo.genero_qtd, erro, tam_erro) != 0) {
        return -1;
    }
    if (validar_categorias(categorias, n_categorias, novo.categoria_ids,
                           &novo.categoria_qtd, erro, tam_erro) != 0) {
        return -1;
    }
    if (validar_atores(atores, n_atores, novo.ator_ids, &novo.ator_qtd,
                       erro, tam_erro) != 0) {
        return -1;
    }

    int id = proximo_id(ARQ_FILMES);
    novo.id = id;
    snprintf(novo.titulo, sizeof(novo.titulo), "%s", titulo);
    novo.ano_lancamento = ano;
    novo.quantidade_total = quantidade_total;
    novo.quantidade_disponivel = quantidade_total;
    novo.ativo = 1;

    char linha[MAX_LINHA];
    montar_linha(&novo, linha, sizeof(linha));
    if (arquivo_append(ARQ_FILMES, linha) != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao gravar o filme no arquivo de dados.");
        return -1;
    }

    if (gravar_relacoes(id, novo.genero_ids, novo.genero_qtd,
                        ARQ_FILME_GENERO) != 0 ||
        gravar_relacoes(id, novo.categoria_ids, novo.categoria_qtd,
                        ARQ_FILME_CATEGORIA) != 0 ||
        gravar_relacoes(id, novo.ator_ids, novo.ator_qtd,
                        ARQ_FILME_ATOR) != 0) {
        remover_linha_filme(id);
        remover_relacoes(id, ARQ_FILME_GENERO);
        remover_relacoes(id, ARQ_FILME_CATEGORIA);
        remover_relacoes(id, ARQ_FILME_ATOR);
        snprintf(erro, tam_erro,
                 "Falha ao gravar as relacoes do filme.");
        return -1;
    }

    if (novo_id != NULL) {
        *novo_id = id;
    }
    return 0;
}

int filme_atualizar(int id, const char *titulo, int ano, int quantidade_total,
                    const int *generos, int n_generos,
                    const int *categorias, int n_categorias,
                    const int *atores, int n_atores,
                    char *erro, size_t tam_erro) {
    Filme atual;
    if (!filme_buscar_id(id, &atual)) {
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }

    if (texto_vazio(titulo)) {
        snprintf(erro, tam_erro, "O titulo do filme e obrigatorio.");
        return -1;
    }
    if (strlen(titulo) >= MAX_TITULO) {
        snprintf(erro, tam_erro, "O titulo do filme e muito longo.");
        return -1;
    }

    Filme duplicado;
    if (filme_buscar_titulo(titulo, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro,
                 "Ja existe outro filme com esse titulo (id %d).",
                 duplicado.id);
        return -1;
    }

    if (quantidade_total < 0) {
        snprintf(erro, tam_erro,
                 "A quantidade total nao pode ser negativa.");
        return -1;
    }
    if (ano != 0 && (ano < 1900 || ano > 2100)) {
        snprintf(erro, tam_erro,
                 "O ano de lancamento deve ser 0 ou estar entre 1900 e 2100.");
        return -1;
    }

    int locadas = atual.quantidade_total - atual.quantidade_disponivel;
    if (locadas < 0) {
        locadas = 0;
    }
    if (quantidade_total < locadas) {
        snprintf(erro, tam_erro,
                 "A quantidade total nao pode ser menor que %d "
                 "(unidades atualmente locadas).",
                 locadas);
        return -1;
    }

    Filme novo;
    if (validar_generos(generos, n_generos, novo.genero_ids,
                        &novo.genero_qtd, erro, tam_erro) != 0) {
        return -1;
    }
    if (validar_categorias(categorias, n_categorias, novo.categoria_ids,
                           &novo.categoria_qtd, erro, tam_erro) != 0) {
        return -1;
    }
    if (validar_atores(atores, n_atores, novo.ator_ids, &novo.ator_qtd,
                       erro, tam_erro) != 0) {
        return -1;
    }

    novo.id = id;
    snprintf(novo.titulo, sizeof(novo.titulo), "%s", titulo);
    novo.ano_lancamento = ano;
    novo.quantidade_total = quantidade_total;
    novo.quantidade_disponivel = quantidade_total - locadas;
    novo.ativo = atual.ativo;

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de filmes.");
        return -1;
    }

    int indice = -1;
    Filme encontrado;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &encontrado);
        if (encontrado.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }

    char linha[MAX_LINHA];
    montar_linha(&novo, linha, sizeof(linha));
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    if (lista.itens[indice] == NULL) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Falha de memoria ao atualizar o filme.");
        return -1;
    }
    int resultado = lista_salvar(&lista, ARQ_FILMES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a atualizacao do filme.");
        return -1;
    }

    if (remover_relacoes(id, ARQ_FILME_GENERO) != 0 ||
        remover_relacoes(id, ARQ_FILME_CATEGORIA) != 0 ||
        remover_relacoes(id, ARQ_FILME_ATOR) != 0 ||
        gravar_relacoes(id, novo.genero_ids, novo.genero_qtd,
                        ARQ_FILME_GENERO) != 0 ||
        gravar_relacoes(id, novo.categoria_ids, novo.categoria_qtd,
                        ARQ_FILME_CATEGORIA) != 0 ||
        gravar_relacoes(id, novo.ator_ids, novo.ator_qtd,
                        ARQ_FILME_ATOR) != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao atualizar as relacoes do filme.");
        return -1;
    }
    return 0;
}

int filme_excluir(int id, char *erro, size_t tam_erro) {
    Filme filme;
    if (!filme_buscar_id(id, &filme)) {
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }
    if (filme_possui_locacoes(id)) {
        snprintf(erro, tam_erro,
                 "O filme possui locacoes registradas e nao pode ser excluido.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de filmes.");
        return -1;
    }

    Filme atual;
    int indice = -1;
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
    int resultado = lista_salvar(&lista, ARQ_FILMES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao do filme.");
        return -1;
    }

    if (remover_relacoes(id, ARQ_FILME_GENERO) != 0 ||
        remover_relacoes(id, ARQ_FILME_CATEGORIA) != 0 ||
        remover_relacoes(id, ARQ_FILME_ATOR) != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao remover as relacoes do filme.");
        return -1;
    }
    return 0;
}

int filme_possui_locacoes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_ITENS) != 0) {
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

int filme_ajustar_disponibilidade(int id, int delta, char *erro,
                                  size_t tam_erro) {
    Filme atual;
    if (!filme_buscar_id(id, &atual)) {
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }

    int nova = atual.quantidade_disponivel + delta;
    if (nova < 0 || nova > atual.quantidade_total) {
        snprintf(erro, tam_erro,
                 "Disponibilidade invalida: deve ficar entre 0 e %d.",
                 atual.quantidade_total);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de filmes.");
        return -1;
    }

    int indice = -1;
    Filme encontrado;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &encontrado);
        if (encontrado.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }

    encontrado.quantidade_disponivel = nova;
    char linha[MAX_LINHA];
    montar_linha(&encontrado, linha, sizeof(linha));
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    if (lista.itens[indice] == NULL) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro,
                 "Falha de memoria ao ajustar a disponibilidade.");
        return -1;
    }
    int resultado = lista_salvar(&lista, ARQ_FILMES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro,
                 "Falha ao salvar a disponibilidade do filme.");
        return -1;
    }
    return 0;
}

int filme_definir_ativo(int id, int ativo, char *erro, size_t tam_erro) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_FILMES) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de filmes.");
        return -1;
    }

    int indice = -1;
    Filme encontrado;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &encontrado);
        if (encontrado.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Filme id %d nao encontrado.", id);
        return -1;
    }

    encontrado.ativo = (ativo != 0) ? 1 : 0;
    char linha[MAX_LINHA];
    montar_linha(&encontrado, linha, sizeof(linha));
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    if (lista.itens[indice] == NULL) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Falha de memoria ao alterar a situacao do filme.");
        return -1;
    }
    int resultado = lista_salvar(&lista, ARQ_FILMES);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a situacao do filme.");
        return -1;
    }
    return 0;
}
