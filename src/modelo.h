#ifndef MODELO_H
#define MODELO_H

/*
 * Modelo de dominio do Sistema de Videolocadora.
 * Todos os tamanhos sao fixos para simplificar a persistencia em arquivos
 * texto e o tratamento de memoria no terminal.
 */

#define MAX_NOME        100
#define MAX_DESC        200
#define MAX_TEXTO       256
#define MAX_CPF          20
#define MAX_TELEFONE     30
#define MAX_EMAIL       100
#define MAX_ENDERECO    200
#define MAX_TITULO      150
#define MAX_DATA         11   /* AAAA-MM-DD + '\0' */
#define MAX_STATUS       20
#define MAX_REGISTROS  1024
#define MAX_RELACOES     32
#define MAX_LINHA      2048
#define MAX_CAMPOS       16

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char descricao[MAX_DESC];
} Genero;

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char descricao[MAX_DESC];
} Categoria;

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char data_nascimento[MAX_DATA];
} Ator;

typedef struct {
    int  id;
    char titulo[MAX_TITULO];
    int  ano_lancamento;
    int  quantidade_total;
    int  quantidade_disponivel;
    int  ativo;

    int  genero_ids[MAX_RELACOES];
    int  genero_qtd;
    int  categoria_ids[MAX_RELACOES];
    int  categoria_qtd;
    int  ator_ids[MAX_RELACOES];
    int  ator_qtd;
} Filme;

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];
    char endereco[MAX_ENDERECO];
    int  ativo;
    int  bloqueado;
} Socio;

typedef struct {
    int  id;
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];
} Funcionario;

typedef struct {
    int  id;
    int  socio_id;
    int  funcionario_id;
    char data_locacao[MAX_DATA];
    char data_prevista[MAX_DATA];
    char status[MAX_STATUS];
} Locacao;

typedef struct {
    int id;
    int locacao_id;
    int filme_id;
    int quantidade;
} ItemLocacao;

typedef struct {
    int  filme_id;
    char titulo[MAX_TITULO];
    int  quantidade_locacoes;
} LinhaRelatorio;

#endif /* MODELO_H */
