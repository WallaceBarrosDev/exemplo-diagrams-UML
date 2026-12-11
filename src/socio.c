#include "socio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"
#include "util.h"

static void preencher(const char *linha, Socio *socio) {
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    snprintf(copia, sizeof(copia), "%s", linha);
    int n = separar(copia, '|', campos, MAX_CAMPOS);

    socio->id = (n > 0) ? atoi(campos[0]) : 0;
    socio->nome[0] = '\0';
    socio->cpf[0] = '\0';
    socio->telefone[0] = '\0';
    socio->email[0] = '\0';
    socio->endereco[0] = '\0';
    socio->ativo = 0;
    socio->bloqueado = 0;
    if (n > 1) {
        snprintf(socio->nome, sizeof(socio->nome), "%s", campos[1]);
    }
    if (n > 2) {
        snprintf(socio->cpf, sizeof(socio->cpf), "%s", campos[2]);
    }
    if (n > 3) {
        snprintf(socio->telefone, sizeof(socio->telefone), "%s", campos[3]);
    }
    if (n > 4) {
        snprintf(socio->email, sizeof(socio->email), "%s", campos[4]);
    }
    if (n > 5) {
        snprintf(socio->endereco, sizeof(socio->endereco), "%s", campos[5]);
    }
    if (n > 6) {
        socio->ativo = atoi(campos[6]);
    }
    if (n > 7) {
        socio->bloqueado = atoi(campos[7]);
    }
}

static void montar_linha(const Socio *socio, char *linha, size_t tam_linha) {
    snprintf(linha, tam_linha, "%d|%s|%s|%s|%s|%s|%d|%d", socio->id, socio->nome,
             socio->cpf, socio->telefone, socio->email, socio->endereco,
             socio->ativo, socio->bloqueado);
}

/* Valida os dados cadastrais comuns a criacao e a atualizacao. */
static int validar_dados(const char *nome, const char *cpf, const char *telefone,
                         const char *email, const char *endereco,
                         char *erro, size_t tam_erro) {
    if (texto_vazio(nome)) {
        snprintf(erro, tam_erro, "O nome do socio e obrigatorio.");
        return -1;
    }
    if (strlen(nome) >= MAX_NOME) {
        snprintf(erro, tam_erro, "O nome do socio e muito longo.");
        return -1;
    }
    if (texto_vazio(cpf)) {
        snprintf(erro, tam_erro, "O CPF do socio e obrigatorio.");
        return -1;
    }
    if (strlen(cpf) >= MAX_CPF) {
        snprintf(erro, tam_erro, "O CPF do socio e muito longo.");
        return -1;
    }
    if (telefone != NULL && strlen(telefone) >= MAX_TELEFONE) {
        snprintf(erro, tam_erro, "O telefone do socio e muito longo.");
        return -1;
    }
    if (email != NULL && strlen(email) >= MAX_EMAIL) {
        snprintf(erro, tam_erro, "O e-mail do socio e muito longo.");
        return -1;
    }
    if (endereco != NULL && strlen(endereco) >= MAX_ENDERECO) {
        snprintf(erro, tam_erro, "O endereco do socio e muito longo.");
        return -1;
    }
    return 0;
}

int socio_listar(Socio *saida, int maximo) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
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

int socio_buscar_id(int id, Socio *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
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

int socio_buscar_cpf(const char *cpf, Socio *saida) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
        return 0;
    }
    int achou = 0;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], saida);
        if (texto_igual(saida->cpf, cpf)) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int socio_criar(const char *nome, const char *cpf, const char *telefone,
                const char *email, const char *endereco,
                int *novo_id, char *erro, size_t tam_erro) {
    if (validar_dados(nome, cpf, telefone, email, endereco, erro, tam_erro) != 0) {
        return -1;
    }

    Socio existente;
    if (socio_buscar_cpf(cpf, &existente)) {
        snprintf(erro, tam_erro, "Ja existe um socio com esse CPF (id %d).",
                 existente.id);
        return -1;
    }

    Socio novo;
    novo.id = proximo_id(ARQ_SOCIOS);
    snprintf(novo.nome, sizeof(novo.nome), "%s", nome);
    snprintf(novo.cpf, sizeof(novo.cpf), "%s", cpf);
    snprintf(novo.telefone, sizeof(novo.telefone), "%s",
             (telefone == NULL) ? "" : telefone);
    snprintf(novo.email, sizeof(novo.email), "%s", (email == NULL) ? "" : email);
    snprintf(novo.endereco, sizeof(novo.endereco), "%s",
             (endereco == NULL) ? "" : endereco);
    novo.ativo = 1;
    novo.bloqueado = 0;

    char linha[MAX_LINHA];
    montar_linha(&novo, linha, sizeof(linha));
    if (arquivo_append(ARQ_SOCIOS, linha) != 0) {
        snprintf(erro, tam_erro, "Falha ao gravar o socio no arquivo de dados.");
        return -1;
    }
    if (novo_id != NULL) {
        *novo_id = novo.id;
    }
    return 0;
}

int socio_atualizar(int id, const char *nome, const char *cpf,
                    const char *telefone, const char *email,
                    const char *endereco, char *erro, size_t tam_erro) {
    if (validar_dados(nome, cpf, telefone, email, endereco, erro, tam_erro) != 0) {
        return -1;
    }

    Socio duplicado;
    if (socio_buscar_cpf(cpf, &duplicado) && duplicado.id != id) {
        snprintf(erro, tam_erro, "Ja existe outro socio com esse CPF (id %d).",
                 duplicado.id);
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de socios.");
        return -1;
    }

    int indice = -1;
    Socio atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Socio id %d nao encontrado.", id);
        return -1;
    }

    /* Dados cadastrais mudam; situacao (ativo/bloqueado) e preservada. */
    snprintf(atual.nome, sizeof(atual.nome), "%s", nome);
    snprintf(atual.cpf, sizeof(atual.cpf), "%s", cpf);
    snprintf(atual.telefone, sizeof(atual.telefone), "%s",
             (telefone == NULL) ? "" : telefone);
    snprintf(atual.email, sizeof(atual.email), "%s", (email == NULL) ? "" : email);
    snprintf(atual.endereco, sizeof(atual.endereco), "%s",
             (endereco == NULL) ? "" : endereco);

    char linha[MAX_LINHA];
    montar_linha(&atual, linha, sizeof(linha));
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado = (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_SOCIOS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a atualizacao do socio.");
        return -1;
    }
    return 0;
}

int socio_possui_locacoes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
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

int socio_possui_locacoes_pendentes(int id) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_LOCACOES) != 0) {
        return 0;
    }
    int achou = 0;
    char copia[MAX_LINHA];
    char *campos[MAX_CAMPOS];
    for (int i = 0; i < lista.qtd; i++) {
        snprintf(copia, sizeof(copia), "%s", lista.itens[i]);
        int n = separar(copia, '|', campos, MAX_CAMPOS);
        if (n >= 6 && atoi(campos[1]) == id &&
            (texto_igual(campos[5], "EmAndamento") ||
             texto_igual(campos[5], "Confirmada"))) {
            achou = 1;
            break;
        }
    }
    lista_liberar(&lista);
    return achou;
}

int socio_excluir(int id, char *erro, size_t tam_erro) {
    Socio socio;
    if (!socio_buscar_id(id, &socio)) {
        snprintf(erro, tam_erro, "Socio id %d nao encontrado.", id);
        return -1;
    }
    if (socio_possui_locacoes(id)) {
        snprintf(erro, tam_erro,
                 "O socio possui locacoes registradas; o historico nao pode ser "
                 "perdido. Sugestao: inative o socio em vez de excluir.");
        return -1;
    }

    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de socios.");
        return -1;
    }
    int indice = -1;
    Socio atual;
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
    int resultado = lista_salvar(&lista, ARQ_SOCIOS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a exclusao do socio.");
        return -1;
    }
    return 0;
}

int socio_definir_situacao(int id, int ativo, int bloqueado,
                           char *erro, size_t tam_erro) {
    Lista lista;
    if (lista_carregar(&lista, ARQ_SOCIOS) != 0) {
        snprintf(erro, tam_erro, "Falha ao ler o arquivo de socios.");
        return -1;
    }

    int indice = -1;
    Socio atual;
    for (int i = 0; i < lista.qtd; i++) {
        preencher(lista.itens[i], &atual);
        if (atual.id == id) {
            indice = i;
            break;
        }
    }
    if (indice < 0) {
        lista_liberar(&lista);
        snprintf(erro, tam_erro, "Socio id %d nao encontrado.", id);
        return -1;
    }

    atual.ativo = (ativo != 0) ? 1 : 0;
    atual.bloqueado = (bloqueado != 0) ? 1 : 0;

    char linha[MAX_LINHA];
    montar_linha(&atual, linha, sizeof(linha));
    free(lista.itens[indice]);
    lista.itens[indice] = duplicar(linha);
    int resultado = (lista.itens[indice] == NULL) ? -1 : lista_salvar(&lista, ARQ_SOCIOS);
    lista_liberar(&lista);

    if (resultado != 0) {
        snprintf(erro, tam_erro, "Falha ao salvar a situacao do socio.");
        return -1;
    }
    return 0;
}
