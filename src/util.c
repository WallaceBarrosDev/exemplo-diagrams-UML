#define _POSIX_C_SOURCE 200809L

#include "util.h"
#include "persistencia.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int entrada_interativa(void) {
    return isatty(STDIN_FILENO);
}

void limpar_tela(void) {
    if (entrada_interativa()) {
        printf("\033[2J\033[H");
    }
}

static void ler_linha(char *destino, size_t tamanho) {
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        printf("\nEntrada encerrada.\n");
        exit(0);
    }
    /* Se a linha nao coube no buffer, descarta o restante para nao
       dessincronizar as leituras seguintes. */
    if (strchr(destino, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descarta */
        }
    }
}

void remover_quebra(char *texto) {
    size_t n = strlen(texto);
    while (n > 0 && (texto[n - 1] == '\n' || texto[n - 1] == '\r')) {
        texto[--n] = '\0';
    }
}

static void aparar(char *texto) {
    size_t n = strlen(texto);
    size_t inicio = 0;
    while (inicio < n && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    if (inicio > 0) {
        memmove(texto, texto + inicio, n - inicio + 1);
        n -= inicio;
    }
    while (n > 0 && isspace((unsigned char)texto[n - 1])) {
        texto[--n] = '\0';
    }
}

void ler_texto(const char *prompt, char *destino, size_t tamanho) {
    printf("%s", prompt);
    fflush(stdout);
    ler_linha(destino, tamanho);
    remover_quebra(destino);
    aparar(destino);
    sanitizar(destino);
}

int ler_inteiro(const char *prompt, int minimo, int maximo) {
    for (;;) {
        char buffer[64];
        printf("%s", prompt);
        fflush(stdout);
        ler_linha(buffer, sizeof(buffer));
        remover_quebra(buffer);
        aparar(buffer);

        char *fim = NULL;
        long valor = strtol(buffer, &fim, 10);
        if (fim != buffer && *fim == '\0' && valor >= minimo && valor <= maximo) {
            return (int)valor;
        }
        printf("Valor invalido. Informe um numero entre %d e %d.\n", minimo, maximo);
    }
}

int ler_inteiro_livre(const char *prompt) {
    for (;;) {
        char buffer[64];
        printf("%s", prompt);
        fflush(stdout);
        ler_linha(buffer, sizeof(buffer));
        remover_quebra(buffer);
        aparar(buffer);

        char *fim = NULL;
        long valor = strtol(buffer, &fim, 10);
        if (fim != buffer && *fim == '\0' && valor >= -2147483647L && valor <= 2147483647L) {
            return (int)valor;
        }
        printf("Valor invalido. Informe um numero inteiro.\n");
    }
}

int ler_sim_nao(const char *prompt) {
    for (;;) {
        char buffer[32];
        printf("%s (S/N): ", prompt);
        fflush(stdout);
        ler_linha(buffer, sizeof(buffer));
        remover_quebra(buffer);
        aparar(buffer);

        if (buffer[0] == '\0') {
            continue;
        }
        char c = (char)tolower((unsigned char)buffer[0]);
        if (c == 's' || c == 'y' || c == '1') {
            return 1;
        }
        if (c == 'n' || c == '0') {
            return 0;
        }
        printf("Resposta invalida. Use S para sim ou N para nao.\n");
    }
}

void data_hoje(char destino[MAX_DATA]) {
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    if (info == NULL) {
        snprintf(destino, MAX_DATA, "0000-00-00");
        return;
    }
    strftime(destino, MAX_DATA, "%Y-%m-%d", info);
}

static int bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int data_valida(const char *data) {
    if (data == NULL || strlen(data) != 10) {
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (data[i] != '-') {
                return 0;
            }
        } else if (!isdigit((unsigned char)data[i])) {
            return 0;
        }
    }

    int ano = atoi(data);
    int mes = atoi(data + 5);
    int dia = atoi(data + 8);
    if (ano < 1900 || ano > 2200 || mes < 1 || mes > 12 || dia < 1) {
        return 0;
    }
    static const int dias_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite = dias_mes[mes - 1];
    if (mes == 2 && bissexto(ano)) {
        limite = 29;
    }
    return dia <= limite;
}

int texto_vazio(const char *texto) {
    if (texto == NULL) {
        return 1;
    }
    for (const char *p = texto; *p != '\0'; p++) {
        if (!isspace((unsigned char)*p)) {
            return 0;
        }
    }
    return 1;
}

int texto_igual(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

void titulo(const char *texto) {
    printf("\n\033[1;36m==== %s ====\033[0m\n", texto);
}

void mensagem_sucesso(const char *texto) {
    printf("\033[1;32m[OK] %s\033[0m\n", texto);
}

void mensagem_erro(const char *texto) {
    printf("\033[1;31m[ERRO] %s\033[0m\n", texto);
}

void mensagem_aviso(const char *texto) {
    printf("\033[1;33m[AVISO] %s\033[0m\n", texto);
}

void pausar(void) {
    if (!entrada_interativa()) {
        return;
    }
    printf("\nPressione Enter para continuar...");
    fflush(stdout);
    char buffer[8];
    (void)fgets(buffer, sizeof(buffer), stdin);
}
