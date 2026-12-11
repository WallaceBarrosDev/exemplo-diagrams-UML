#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>
#include "modelo.h"

int  entrada_interativa(void);

void limpar_tela(void);
void pausar(void);
void ler_texto(const char *prompt, char *destino, size_t tamanho);
int  ler_inteiro(const char *prompt, int minimo, int maximo);
int  ler_inteiro_livre(const char *prompt);
int  ler_sim_nao(const char *prompt);

void data_hoje(char destino[MAX_DATA]);
int  data_valida(const char *data);
int  texto_vazio(const char *texto);
int  texto_igual(const char *a, const char *b);
void remover_quebra(char *texto);

void titulo(const char *texto);
void mensagem_sucesso(const char *texto);
void mensagem_erro(const char *texto);
void mensagem_aviso(const char *texto);

#endif /* UTIL_H */
