#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include <stddef.h>

/* Diretorio e arquivos de dados (persistencia nativa em texto). */
#define DIR_DADOS            "data"
#define ARQ_GENEROS          "data/generos.dat"
#define ARQ_CATEGORIAS       "data/categorias.dat"
#define ARQ_ATORES           "data/atores.dat"
#define ARQ_FILMES           "data/filmes.dat"
#define ARQ_SOCIOS           "data/socios.dat"
#define ARQ_FUNCIONARIOS     "data/funcionarios.dat"
#define ARQ_LOCACOES         "data/locacoes.dat"
#define ARQ_ITENS            "data/itens.dat"
#define ARQ_FILME_GENERO     "data/filme_genero.dat"
#define ARQ_FILME_CATEGORIA  "data/filme_categoria.dat"
#define ARQ_FILME_ATOR       "data/filme_ator.dat"

/* Lista dinamica de linhas de texto (cada linha = um registro). */
typedef struct {
    char **itens;
    int    qtd;
    int    cap;
} Lista;

void lista_init(Lista *lista);
void lista_liberar(Lista *lista);
int  lista_carregar(Lista *lista, const char *arquivo);
int  lista_salvar(const Lista *lista, const char *arquivo);
int  lista_adicionar(Lista *lista, const char *linha);
void lista_remover(Lista *lista, int indice);
int  lista_vazia(const Lista *lista);

/* Infraestrutura de arquivos. */
int   dados_inicializar(void);
int   proximo_id(const char *arquivo);
int   separar(char *linha, char separador, char *campos[], int maximo);
char *duplicar(const char *texto);
void  sanitizar(char *texto);
int   arquivo_append(const char *arquivo, const char *linha);

#endif /* PERSISTENCIA_H */
