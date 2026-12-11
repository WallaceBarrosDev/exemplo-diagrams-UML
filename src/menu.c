#include "menu.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ator.h"
#include "categoria.h"
#include "filme.h"
#include "funcionario.h"
#include "genero.h"
#include "locacao.h"
#include "persistencia.h"
#include "relatorio.h"
#include "socio.h"
#include "util.h"

#define MAX_LISTA 256

static int g_funcionario_id = 0;
static char g_funcionario_nome[MAX_NOME] = "";

static void cabecalho(const char *secao) {
    limpar_tela();
    printf("\033[1;36m============================================================\033[0m\n");
    printf("\033[1;36m              VIDEOLOCADORA  -  %-18s\033[0m\n", secao);
    if (g_funcionario_id > 0) {
        printf(" Funcionario: %s (id %d)\n", g_funcionario_nome, g_funcionario_id);
    }
    printf("\033[1;36m============================================================\033[0m\n");
}

/* ------------------------------------------------------------------ */
/* Entrada auxiliar                                                    */
/* ------------------------------------------------------------------ */

static int ler_inteiro_opcional(const char *rotulo, int atual, int minimo, int maximo) {
    char prompt[256];
    snprintf(prompt, sizeof(prompt), "%s [%d]: ", rotulo, atual);
    for (;;) {
        char buffer[64];
        ler_texto(prompt, buffer, sizeof(buffer));
        if (buffer[0] == '\0') {
            return atual;
        }
        char *fim = NULL;
        long valor = strtol(buffer, &fim, 10);
        if (fim != buffer && *fim == '\0' && valor >= minimo && valor <= maximo) {
            return (int)valor;
        }
        printf("Valor invalido. Informe um numero entre %d e %d.\n", minimo, maximo);
    }
}

static void ler_texto_opcional(const char *rotulo, const char *atual,
                               char *destino, size_t tamanho) {
    char prompt[512];
    snprintf(prompt, sizeof(prompt), "%s [%s]: ", rotulo, atual);
    char buffer[MAX_TEXTO];
    ler_texto(prompt, buffer, sizeof(buffer));
    if (buffer[0] == '\0') {
        snprintf(destino, tamanho, "%s", atual);
    } else {
        snprintf(destino, tamanho, "%.*s", (int)(tamanho > 0 ? tamanho - 1 : 0), buffer);
    }
}

static int id_existe(int tipo, int id) {
    if (tipo == 1) {
        Genero g;
        return genero_buscar_id(id, &g);
    }
    if (tipo == 2) {
        Categoria c;
        return categoria_buscar_id(id, &c);
    }
    Ator a;
    return ator_buscar_id(id, &a);
}

/* Le uma lista de ids positivos separados por espaco, virgula ou ponto-e-virgula. */
static int ler_ids(const char *prompt, int *ids, int maximo, int *sem_entrada) {
    char buffer[MAX_LINHA];
    ler_texto(prompt, buffer, sizeof(buffer));

    if (buffer[0] == '\0') {
        if (sem_entrada != NULL) {
            *sem_entrada = 1;
        }
        return 0;
    }
    if (sem_entrada != NULL) {
        *sem_entrada = 0;
    }
    if (strcmp(buffer, "-") == 0) {
        return 0;
    }

    int qtd = 0;
    char *p = buffer;
    while (*p != '\0') {
        while (*p != '\0' && !isdigit((unsigned char)*p) && *p != '-') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        char *fim = NULL;
        long valor = strtol(p, &fim, 10);
        if (fim == p) {
            p++;
            continue;
        }
        if (valor > 0 && valor <= 999999) {
            int id = (int)valor;
            int duplicado = 0;
            for (int i = 0; i < qtd; i++) {
                if (ids[i] == id) {
                    duplicado = 1;
                    break;
                }
            }
            if (!duplicado && qtd < maximo) {
                ids[qtd++] = id;
            }
        }
        p = fim;
    }
    return qtd;
}

static void filtrar_ids(int tipo, int *ids, int *qtd) {
    int validos = 0;
    for (int i = 0; i < *qtd; i++) {
        if (id_existe(tipo, ids[i])) {
            ids[validos++] = ids[i];
        } else {
            char aviso[128];
            snprintf(aviso, sizeof(aviso), "Id %d inexistente; ignorado.", ids[i]);
            mensagem_aviso(aviso);
        }
    }
    *qtd = validos;
}

static void data_mais_dias(int dias, char destino[MAX_DATA]) {
    time_t futuro = time(NULL) + (time_t)dias * 86400;
    struct tm *info = localtime(&futuro);
    if (info == NULL) {
        snprintf(destino, MAX_DATA, "0000-00-00");
        return;
    }
    strftime(destino, MAX_DATA, "%Y-%m-%d", info);
}

/* ------------------------------------------------------------------ */
/* Listagens                                                          */
/* ------------------------------------------------------------------ */

static int listar_generos(void) {
    Genero lista[MAX_LISTA];
    int total = genero_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhum genero cadastrado.");
        return 0;
    }
    printf("\n%-6s %-30s %s\n", "ID", "Nome", "Descricao");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-6d %-30.30s %s\n", lista[i].id, lista[i].nome,
               lista[i].descricao[0] ? lista[i].descricao : "-");
    }
    return total;
}

static int listar_categorias(void) {
    Categoria lista[MAX_LISTA];
    int total = categoria_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhuma categoria cadastrada.");
        return 0;
    }
    printf("\n%-6s %-30s %s\n", "ID", "Nome", "Descricao");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-6d %-30.30s %s\n", lista[i].id, lista[i].nome,
               lista[i].descricao[0] ? lista[i].descricao : "-");
    }
    return total;
}

static int listar_atores(void) {
    Ator lista[MAX_LISTA];
    int total = ator_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhum ator cadastrado.");
        return 0;
    }
    printf("\n%-6s %-30s %s\n", "ID", "Nome", "Nascimento");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-6d %-30.30s %s\n", lista[i].id, lista[i].nome,
               lista[i].data_nascimento[0] ? lista[i].data_nascimento : "-");
    }
    return total;
}

static void imprimir_nomes_relacoes(const int *ids, int qtd, int tipo) {
    if (qtd == 0) {
        printf("-");
        return;
    }
    for (int i = 0; i < qtd; i++) {
        if (i > 0) {
            printf(", ");
        }
        if (tipo == 1) {
            Genero g;
            printf("%s", genero_buscar_id(ids[i], &g) ? g.nome : "?");
        } else if (tipo == 2) {
            Categoria c;
            printf("%s", categoria_buscar_id(ids[i], &c) ? c.nome : "?");
        } else {
            Ator a;
            printf("%s", ator_buscar_id(ids[i], &a) ? a.nome : "?");
        }
    }
}

static int contem_id(const int *ids, int qtd, int id) {
    for (int i = 0; i < qtd; i++) {
        if (ids[i] == id) {
            return 1;
        }
    }
    return 0;
}

static void listar_filmes_associados(int tipo, int id) {
    Filme filmes[MAX_LISTA];
    int total = filme_listar(filmes, MAX_LISTA);
    int achou = 0;
    printf("\nFilmes associados:\n");
    for (int i = 0; i < total; i++) {
        int relacionado = 0;
        if (tipo == 1) {
            relacionado = contem_id(filmes[i].genero_ids, filmes[i].genero_qtd, id);
        } else if (tipo == 2) {
            relacionado = contem_id(filmes[i].categoria_ids, filmes[i].categoria_qtd, id);
        } else {
            relacionado = contem_id(filmes[i].ator_ids, filmes[i].ator_qtd, id);
        }
        if (relacionado) {
            printf("  - %s (id %d)\n", filmes[i].titulo, filmes[i].id);
            achou = 1;
        }
    }
    if (!achou) {
        mensagem_aviso("Nenhum filme associado.");
    }
}

static int listar_filmes(void) {
    Filme lista[MAX_LISTA];
    int total = filme_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhum filme cadastrado.");
        return 0;
    }
    printf("\n%-5s %-28s %-6s %-10s %-8s %s\n",
           "ID", "Titulo", "Ano", "Disp/Total", "Situacao", "Generos");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-5d %-28.28s %-6d %3d/%-6d %-8s ",
               lista[i].id, lista[i].titulo, lista[i].ano_lancamento,
               lista[i].quantidade_disponivel, lista[i].quantidade_total,
               lista[i].ativo ? "Ativo" : "Inativo");
        imprimir_nomes_relacoes(lista[i].genero_ids, lista[i].genero_qtd, 1);
        printf("\n");
    }
    return total;
}

static int listar_filmes_disponiveis(void) {
    Filme lista[MAX_LISTA];
    int total = filme_listar(lista, MAX_LISTA);
    int mostrados = 0;
    printf("\n%-5s %-32s %-6s %s\n", "ID", "Titulo", "Ano", "Disponiveis");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        if (!lista[i].ativo || lista[i].quantidade_disponivel <= 0) {
            continue;
        }
        printf("%-5d %-32.32s %-6d %d\n", lista[i].id, lista[i].titulo,
               lista[i].ano_lancamento, lista[i].quantidade_disponivel);
        mostrados++;
    }
    if (mostrados == 0) {
        mensagem_aviso("Nenhum filme disponivel para locacao.");
    }
    return mostrados;
}

static int listar_socios(void) {
    Socio lista[MAX_LISTA];
    int total = socio_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhum socio cadastrado.");
        return 0;
    }
    printf("\n%-5s %-26s %-16s %-10s %s\n",
           "ID", "Nome", "CPF", "Situacao", "Telefone");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        const char *situacao = lista[i].ativo ? "Ativo" : "Inativo";
        if (lista[i].bloqueado) {
            situacao = "Bloqueado";
        }
        printf("%-5d %-26.26s %-16.16s %-10s %s\n", lista[i].id, lista[i].nome,
               lista[i].cpf, situacao, lista[i].telefone);
    }
    return total;
}

static int listar_funcionarios(void) {
    Funcionario lista[MAX_LISTA];
    int total = funcionario_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhum funcionario cadastrado.");
        return 0;
    }
    printf("\n%-5s %-30s %-18s %s\n", "ID", "Nome", "CPF", "Email");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-5d %-30.30s %-18.18s %s\n", lista[i].id, lista[i].nome,
               lista[i].cpf, lista[i].email);
    }
    return total;
}

static int listar_locacoes(void) {
    Locacao lista[MAX_LISTA];
    int total = locacao_listar(lista, MAX_LISTA);
    if (total == 0) {
        mensagem_aviso("Nenhuma locacao registrada.");
        return 0;
    }
    printf("\n%-5s %-22s %-14s %-12s %-12s %s\n",
           "ID", "Socio", "Funcionario", "Locacao", "Devolucao", "Status");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        Socio socio;
        Funcionario funcionario;
        socio_buscar_id(lista[i].socio_id, &socio);
        funcionario_buscar_id(lista[i].funcionario_id, &funcionario);
        printf("%-5d %-22.22s %-14.14s %-12s %-12s %s\n",
               lista[i].id, socio.nome, funcionario.nome,
               lista[i].data_locacao, lista[i].data_prevista, lista[i].status);
    }
    return total;
}

static void mostrar_detalhes_locacao(int id) {
    Locacao locacao;
    if (!locacao_buscar_id(id, &locacao)) {
        mensagem_erro("Locacao nao encontrada.");
        return;
    }
    Socio socio;
    Funcionario funcionario;
    socio_buscar_id(locacao.socio_id, &socio);
    funcionario_buscar_id(locacao.funcionario_id, &funcionario);

    printf("\nLocacao #%d\n", locacao.id);
    printf("  Socio......: %s (id %d)\n", socio.nome, socio.id);
    printf("  Funcionario: %s (id %d)\n", funcionario.nome, funcionario.id);
    printf("  Locacao....: %s\n", locacao.data_locacao);
    printf("  Devolucao..: %s\n", locacao.data_prevista);
    printf("  Status.....: %s\n", locacao.status);

    ItemLocacao itens[MAX_RELACOES];
    int n = locacao_listar_itens(id, itens, MAX_RELACOES);
    printf("  Itens......: %d\n", n);
    for (int i = 0; i < n; i++) {
        Filme filme;
        if (filme_buscar_id(itens[i].filme_id, &filme)) {
            printf("    - %dx %s\n", itens[i].quantidade, filme.titulo);
        } else {
            printf("    - %dx filme id %d\n", itens[i].quantidade, itens[i].filme_id);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Generos                                                            */
/* ------------------------------------------------------------------ */

static void cadastrar_genero(void) {
    cabecalho("Generos > Cadastrar");
    char nome[MAX_NOME];
    char descricao[MAX_DESC];
    ler_texto("Nome do genero: ", nome, sizeof(nome));
    ler_texto("Descricao (opcional): ", descricao, sizeof(descricao));

    int id = 0;
    char erro[256];
    if (genero_criar(nome, descricao, &id, erro, sizeof(erro)) == 0) {
        printf("\n");
        mensagem_sucesso("Genero cadastrado com sucesso.");
        printf("ID gerado: %d\n", id);
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void atualizar_genero(void) {
    cabecalho("Generos > Atualizar");
    if (listar_generos() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do genero (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Genero atual;
    if (!genero_buscar_id(id, &atual)) {
        mensagem_erro("Genero nao encontrado.");
        pausar();
        return;
    }

    char nome[MAX_NOME];
    char descricao[MAX_DESC];
    ler_texto_opcional("Nome", atual.nome, nome, sizeof(nome));
    ler_texto_opcional("Descricao", atual.descricao, descricao, sizeof(descricao));

    char erro[256];
    if (genero_atualizar(id, nome, descricao, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Genero atualizado com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_genero(void) {
    cabecalho("Generos > Excluir");
    if (listar_generos() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do genero (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Genero atual;
    if (!genero_buscar_id(id, &atual)) {
        mensagem_erro("Genero nao encontrado.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao do genero")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (genero_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Genero excluido com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void consultar_genero(void) {
    cabecalho("Generos > Consultar");
    if (listar_generos() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do genero para detalhes (0 volta): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Genero genero;
    if (!genero_buscar_id(id, &genero)) {
        mensagem_erro("Genero nao encontrado.");
        pausar();
        return;
    }
    printf("\nID.......: %d\n", genero.id);
    printf("Nome.....: %s\n", genero.nome);
    printf("Descricao: %s\n", genero.descricao[0] ? genero.descricao : "-");
    listar_filmes_associados(1, id);
    pausar();
}

static void menu_generos(void) {
    for (;;) {
        cabecalho("Gerenciar Generos");
        printf("1 - Cadastrar genero\n");
        printf("2 - Consultar generos\n");
        printf("3 - Atualizar genero\n");
        printf("4 - Excluir genero\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 4);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_genero(); break;
            case 2: consultar_genero(); break;
            case 3: atualizar_genero(); break;
            case 4: excluir_genero(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Categorias                                                         */
/* ------------------------------------------------------------------ */

static void cadastrar_categoria(void) {
    cabecalho("Categorias > Cadastrar");
    char nome[MAX_NOME];
    char descricao[MAX_DESC];
    ler_texto("Nome da categoria: ", nome, sizeof(nome));
    ler_texto("Descricao (opcional): ", descricao, sizeof(descricao));

    int id = 0;
    char erro[256];
    if (categoria_criar(nome, descricao, &id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Categoria cadastrada com sucesso.");
        printf("ID gerado: %d\n", id);
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void atualizar_categoria(void) {
    cabecalho("Categorias > Atualizar");
    if (listar_categorias() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da categoria (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Categoria atual;
    if (!categoria_buscar_id(id, &atual)) {
        mensagem_erro("Categoria nao encontrada.");
        pausar();
        return;
    }
    char nome[MAX_NOME];
    char descricao[MAX_DESC];
    ler_texto_opcional("Nome", atual.nome, nome, sizeof(nome));
    ler_texto_opcional("Descricao", atual.descricao, descricao, sizeof(descricao));

    char erro[256];
    if (categoria_atualizar(id, nome, descricao, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Categoria atualizada com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_categoria(void) {
    cabecalho("Categorias > Excluir");
    if (listar_categorias() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da categoria (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Categoria atual;
    if (!categoria_buscar_id(id, &atual)) {
        mensagem_erro("Categoria nao encontrada.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao da categoria")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (categoria_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Categoria excluida com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void consultar_categoria(void) {
    cabecalho("Categorias > Consultar");
    if (listar_categorias() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da categoria para detalhes (0 volta): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Categoria categoria;
    if (!categoria_buscar_id(id, &categoria)) {
        mensagem_erro("Categoria nao encontrada.");
        pausar();
        return;
    }
    printf("\nID.......: %d\n", categoria.id);
    printf("Nome.....: %s\n", categoria.nome);
    printf("Descricao: %s\n", categoria.descricao[0] ? categoria.descricao : "-");
    listar_filmes_associados(2, id);
    pausar();
}

static void menu_categorias(void) {
    for (;;) {
        cabecalho("Gerenciar Categorias");
        printf("1 - Cadastrar categoria\n");
        printf("2 - Consultar categorias\n");
        printf("3 - Atualizar categoria\n");
        printf("4 - Excluir categoria\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 4);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_categoria(); break;
            case 2: consultar_categoria(); break;
            case 3: atualizar_categoria(); break;
            case 4: excluir_categoria(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Atores                                                             */
/* ------------------------------------------------------------------ */

static void cadastrar_ator(void) {
    cabecalho("Atores > Cadastrar");
    char nome[MAX_NOME];
    char nascimento[MAX_DATA];
    ler_texto("Nome do ator: ", nome, sizeof(nome));
    ler_texto("Data de nascimento (AAAA-MM-DD, opcional): ", nascimento, sizeof(nascimento));

    int id = 0;
    char erro[256];
    if (ator_criar(nome, nascimento, &id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Ator cadastrado com sucesso.");
        printf("ID gerado: %d\n", id);
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void atualizar_ator(void) {
    cabecalho("Atores > Atualizar");
    if (listar_atores() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do ator (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Ator atual;
    if (!ator_buscar_id(id, &atual)) {
        mensagem_erro("Ator nao encontrado.");
        pausar();
        return;
    }
    char nome[MAX_NOME];
    char nascimento[MAX_DATA];
    ler_texto_opcional("Nome", atual.nome, nome, sizeof(nome));
    ler_texto_opcional("Nascimento", atual.data_nascimento, nascimento, sizeof(nascimento));

    char erro[256];
    if (ator_atualizar(id, nome, nascimento, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Ator atualizado com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_ator(void) {
    cabecalho("Atores > Excluir");
    if (listar_atores() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do ator (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Ator atual;
    if (!ator_buscar_id(id, &atual)) {
        mensagem_erro("Ator nao encontrado.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao do ator")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (ator_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Ator excluido com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void consultar_ator(void) {
    cabecalho("Atores > Consultar");
    if (listar_atores() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do ator para detalhes (0 volta): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Ator ator;
    if (!ator_buscar_id(id, &ator)) {
        mensagem_erro("Ator nao encontrado.");
        pausar();
        return;
    }
    printf("\nID........: %d\n", ator.id);
    printf("Nome......: %s\n", ator.nome);
    printf("Nascimento: %s\n", ator.data_nascimento[0] ? ator.data_nascimento : "-");
    listar_filmes_associados(3, id);
    pausar();
}

static void menu_atores(void) {
    for (;;) {
        cabecalho("Gerenciar Atores");
        printf("1 - Cadastrar ator\n");
        printf("2 - Consultar atores\n");
        printf("3 - Atualizar ator\n");
        printf("4 - Excluir ator\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 4);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_ator(); break;
            case 2: consultar_ator(); break;
            case 3: atualizar_ator(); break;
            case 4: excluir_ator(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Filmes                                                             */
/* ------------------------------------------------------------------ */

static void selecionar_relacoes_filme(int *ids, int *qtd, int tipo) {
    if (tipo == 1) {
        listar_generos();
    } else if (tipo == 2) {
        listar_categorias();
    } else {
        listar_atores();
    }
    *qtd = ler_ids("Informe os IDs separados por espaco (Enter = nenhum): ",
                   ids, MAX_RELACOES, NULL);
    filtrar_ids(tipo, ids, qtd);
}

static void cadastrar_filme(void) {
    cabecalho("Filmes > Cadastrar");
    char titulo[MAX_TITULO];
    ler_texto("Titulo do filme: ", titulo, sizeof(titulo));
    int ano = ler_inteiro("Ano de lancamento (0 para nao informar): ", 0, 2100);
    int quantidade = ler_inteiro("Quantidade total de copias: ", 0, 100000);

    int generos[MAX_RELACOES];
    int categorias[MAX_RELACOES];
    int atores[MAX_RELACOES];
    int n_generos = 0;
    int n_categorias = 0;
    int n_atores = 0;

    printf("\n");
    selecionar_relacoes_filme(generos, &n_generos, 1);
    printf("\n");
    selecionar_relacoes_filme(categorias, &n_categorias, 2);
    printf("\n");
    selecionar_relacoes_filme(atores, &n_atores, 3);

    int id = 0;
    char erro[256];
    if (filme_criar(titulo, ano, quantidade,
                    generos, n_generos, categorias, n_categorias, atores, n_atores,
                    &id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Filme cadastrado com sucesso.");
        printf("ID gerado: %d\n", id);
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void atualizar_filme(void) {
    cabecalho("Filmes > Atualizar");
    if (listar_filmes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do filme (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Filme atual;
    if (!filme_buscar_id(id, &atual)) {
        mensagem_erro("Filme nao encontrado.");
        pausar();
        return;
    }

    char titulo[MAX_TITULO];
    ler_texto_opcional("Titulo", atual.titulo, titulo, sizeof(titulo));
    int ano = ler_inteiro_opcional("Ano de lancamento", atual.ano_lancamento, 0, 2100);
    int quantidade = ler_inteiro_opcional("Quantidade total de copias",
                                          atual.quantidade_total, 0, 100000);

    int generos[MAX_RELACOES];
    int categorias[MAX_RELACOES];
    int atores[MAX_RELACOES];
    int n_generos = atual.genero_qtd;
    int n_categorias = atual.categoria_qtd;
    int n_atores = atual.ator_qtd;
    for (int i = 0; i < atual.genero_qtd; i++) {
        generos[i] = atual.genero_ids[i];
    }
    for (int i = 0; i < atual.categoria_qtd; i++) {
        categorias[i] = atual.categoria_ids[i];
    }
    for (int i = 0; i < atual.ator_qtd; i++) {
        atores[i] = atual.ator_ids[i];
    }

    printf("\nGeneros atuais: ");
    imprimir_nomes_relacoes(atual.genero_ids, atual.genero_qtd, 1);
    int sem_entrada = 0;
    int novos[MAX_RELACOES];
    int qtd = ler_ids("Novos IDs de generos (Enter mantem, '-' remove): ",
                      novos, MAX_RELACOES, &sem_entrada);
    if (!sem_entrada) {
        n_generos = qtd;
        filtrar_ids(1, novos, &n_generos);
        for (int i = 0; i < n_generos; i++) {
            generos[i] = novos[i];
        }
    }

    printf("\nCategorias atuais: ");
    imprimir_nomes_relacoes(atual.categoria_ids, atual.categoria_qtd, 2);
    qtd = ler_ids("Novos IDs de categorias (Enter mantem, '-' remove): ",
                  novos, MAX_RELACOES, &sem_entrada);
    if (!sem_entrada) {
        n_categorias = qtd;
        filtrar_ids(2, novos, &n_categorias);
        for (int i = 0; i < n_categorias; i++) {
            categorias[i] = novos[i];
        }
    }

    printf("\nAtores atuais: ");
    imprimir_nomes_relacoes(atual.ator_ids, atual.ator_qtd, 3);
    qtd = ler_ids("Novos IDs de atores (Enter mantem, '-' remove): ",
                  novos, MAX_RELACOES, &sem_entrada);
    if (!sem_entrada) {
        n_atores = qtd;
        filtrar_ids(3, novos, &n_atores);
        for (int i = 0; i < n_atores; i++) {
            atores[i] = novos[i];
        }
    }

    char erro[256];
    if (filme_atualizar(id, titulo, ano, quantidade,
                        generos, n_generos, categorias, n_categorias, atores, n_atores,
                        erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Filme atualizado com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_filme(void) {
    cabecalho("Filmes > Excluir");
    if (listar_filmes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do filme (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Filme atual;
    if (!filme_buscar_id(id, &atual)) {
        mensagem_erro("Filme nao encontrado.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao do filme")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (filme_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Filme excluido com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void alterar_situacao_filme(void) {
    cabecalho("Filmes > Alterar Situacao");
    if (listar_filmes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do filme (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Filme filme;
    if (!filme_buscar_id(id, &filme)) {
        mensagem_erro("Filme nao encontrado.");
        pausar();
        return;
    }
    printf("\nFilme: %s\nSituacao atual: %s\n",
           filme.titulo, filme.ativo ? "Ativo" : "Inativo");
    printf("1 - Ativar\n");
    printf("2 - Inativar\n");
    printf("0 - Cancelar\n");
    int opcao = ler_inteiro("Opcao: ", 0, 2);
    if (opcao == 0) {
        return;
    }
    int ativo = (opcao == 1) ? 1 : 0;
    char erro[256];
    if (filme_definir_ativo(id, ativo, erro, sizeof(erro)) == 0) {
        mensagem_sucesso(ativo ? "Filme ativado." : "Filme inativado.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void menu_filmes(void) {
    for (;;) {
        cabecalho("Gerenciar Filmes");
        printf("1 - Cadastrar filme\n");
        printf("2 - Consultar filmes\n");
        printf("3 - Atualizar filme\n");
        printf("4 - Excluir filme\n");
        printf("5 - Alterar situacao (ativar/inativar)\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 5);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_filme(); break;
            case 2: cabecalho("Filmes > Consultar"); listar_filmes(); pausar(); break;
            case 3: atualizar_filme(); break;
            case 4: excluir_filme(); break;
            case 5: alterar_situacao_filme(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Socios                                                             */
/* ------------------------------------------------------------------ */

static int cadastrar_socio_fluxo(void) {
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];
    char endereco[MAX_ENDERECO];

    ler_texto("Nome do socio: ", nome, sizeof(nome));
    ler_texto("CPF: ", cpf, sizeof(cpf));
    ler_texto("Telefone: ", telefone, sizeof(telefone));
    ler_texto("Email: ", email, sizeof(email));
    ler_texto("Endereco: ", endereco, sizeof(endereco));

    int id = 0;
    char erro[256];
    if (socio_criar(nome, cpf, telefone, email, endereco,
                    &id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Socio cadastrado com sucesso.");
        printf("ID gerado: %d\n", id);
        return id;
    }
    mensagem_erro(erro);
    return -1;
}

static void cadastrar_socio(void) {
    cabecalho("Socios > Cadastrar");
    (void)cadastrar_socio_fluxo();
    pausar();
}

static void atualizar_socio(void) {
    cabecalho("Socios > Atualizar");
    if (listar_socios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do socio (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Socio atual;
    if (!socio_buscar_id(id, &atual)) {
        mensagem_erro("Socio nao encontrado.");
        pausar();
        return;
    }
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];
    char endereco[MAX_ENDERECO];

    ler_texto_opcional("Nome", atual.nome, nome, sizeof(nome));
    ler_texto_opcional("CPF", atual.cpf, cpf, sizeof(cpf));
    ler_texto_opcional("Telefone", atual.telefone, telefone, sizeof(telefone));
    ler_texto_opcional("Email", atual.email, email, sizeof(email));
    ler_texto_opcional("Endereco", atual.endereco, endereco, sizeof(endereco));

    char erro[256];
    if (socio_atualizar(id, nome, cpf, telefone, email, endereco,
                        erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Socio atualizado com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void situacao_socio(void) {
    cabecalho("Socios > Situacao");
    if (listar_socios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do socio (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Socio atual;
    if (!socio_buscar_id(id, &atual)) {
        mensagem_erro("Socio nao encontrado.");
        pausar();
        return;
    }

    printf("\nSocio: %s\n", atual.nome);
    printf("Ativo: %s | Bloqueado: %s\n",
           atual.ativo ? "sim" : "nao", atual.bloqueado ? "sim" : "nao");
    printf("1 - Ativar\n");
    printf("2 - Inativar\n");
    printf("3 - Bloquear\n");
    printf("4 - Desbloquear\n");
    printf("0 - Cancelar\n");
    int opcao = ler_inteiro("Opcao: ", 0, 4);
    if (opcao == 0) {
        return;
    }

    int ativo = atual.ativo;
    int bloqueado = atual.bloqueado;
    if (opcao == 1) {
        if (socio_possui_locacoes_pendentes(id)) {
            mensagem_erro("O socio possui locacoes pendentes e nao pode ser reativado.");
            pausar();
            return;
        }
        ativo = 1;
    } else if (opcao == 2) {
        ativo = 0;
    } else if (opcao == 3) {
        bloqueado = 1;
    } else if (opcao == 4) {
        bloqueado = 0;
    }

    char erro[256];
    if (socio_definir_situacao(id, ativo, bloqueado, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Situacao do socio atualizada.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_socio(void) {
    cabecalho("Socios > Excluir");
    if (listar_socios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do socio (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Socio atual;
    if (!socio_buscar_id(id, &atual)) {
        mensagem_erro("Socio nao encontrado.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao do socio")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (socio_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Socio excluido com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void consultar_socio(void) {
    cabecalho("Socios > Consultar");
    if (listar_socios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do socio para detalhes (0 volta): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Socio socio;
    if (!socio_buscar_id(id, &socio)) {
        mensagem_erro("Socio nao encontrado.");
        pausar();
        return;
    }

    printf("\nID.......: %d\n", socio.id);
    printf("Nome.....: %s\n", socio.nome);
    printf("CPF......: %s\n", socio.cpf);
    printf("Telefone.: %s\n", socio.telefone[0] ? socio.telefone : "-");
    printf("Email....: %s\n", socio.email[0] ? socio.email : "-");
    printf("Endereco.: %s\n", socio.endereco[0] ? socio.endereco : "-");
    printf("Situacao.: %s%s\n", socio.ativo ? "Ativo" : "Inativo",
           socio.bloqueado ? " / Bloqueado" : "");

    Locacao locacoes[MAX_REGISTROS];
    int total = locacao_listar(locacoes, MAX_REGISTROS);
    int achou = 0;
    printf("\nHistorico de locacoes:\n");
    for (int i = 0; i < total; i++) {
        if (locacoes[i].socio_id != id) {
            continue;
        }
        printf("  #%d - %s - prev. %s - %s\n", locacoes[i].id,
               locacoes[i].data_locacao, locacoes[i].data_prevista,
               locacoes[i].status);
        achou = 1;
    }
    if (!achou) {
        mensagem_aviso("Nenhuma locacao registrada para este socio.");
    } else if (socio_possui_locacoes_pendentes(id)) {
        mensagem_aviso("O socio possui locacoes pendentes.");
    }
    pausar();
}

static void menu_socios(void) {
    for (;;) {
        cabecalho("Gerenciar Socios");
        printf("1 - Cadastrar socio\n");
        printf("2 - Consultar socios\n");
        printf("3 - Atualizar socio\n");
        printf("4 - Alterar situacao (ativar/inativar/bloquear)\n");
        printf("5 - Excluir socio\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 5);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_socio(); break;
            case 2: consultar_socio(); break;
            case 3: atualizar_socio(); break;
            case 4: situacao_socio(); break;
            case 5: excluir_socio(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Funcionarios                                                       */
/* ------------------------------------------------------------------ */

static int cadastrar_funcionario_fluxo(void) {
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];

    ler_texto("Nome do funcionario: ", nome, sizeof(nome));
    ler_texto("CPF: ", cpf, sizeof(cpf));
    ler_texto("Telefone: ", telefone, sizeof(telefone));
    ler_texto("Email: ", email, sizeof(email));

    int id = 0;
    char erro[256];
    if (funcionario_criar(nome, cpf, telefone, email, &id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Funcionario cadastrado com sucesso.");
        printf("ID gerado: %d\n", id);
        return id;
    }
    mensagem_erro(erro);
    return -1;
}

static void cadastrar_funcionario(void) {
    cabecalho("Funcionarios > Cadastrar");
    (void)cadastrar_funcionario_fluxo();
    pausar();
}

static void atualizar_funcionario(void) {
    cabecalho("Funcionarios > Atualizar");
    if (listar_funcionarios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do funcionario (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    Funcionario atual;
    if (!funcionario_buscar_id(id, &atual)) {
        mensagem_erro("Funcionario nao encontrado.");
        pausar();
        return;
    }
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char email[MAX_EMAIL];

    ler_texto_opcional("Nome", atual.nome, nome, sizeof(nome));
    ler_texto_opcional("CPF", atual.cpf, cpf, sizeof(cpf));
    ler_texto_opcional("Telefone", atual.telefone, telefone, sizeof(telefone));
    ler_texto_opcional("Email", atual.email, email, sizeof(email));

    char erro[256];
    if (funcionario_atualizar(id, nome, cpf, telefone, email,
                              erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Funcionario atualizado com sucesso.");
        if (id == g_funcionario_id) {
            snprintf(g_funcionario_nome, sizeof(g_funcionario_nome), "%s", nome);
        }
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void excluir_funcionario(void) {
    cabecalho("Funcionarios > Excluir");
    if (listar_funcionarios() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID do funcionario (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    if (id == g_funcionario_id) {
        mensagem_erro("Nao e possivel excluir o funcionario atualmente logado.");
        pausar();
        return;
    }
    Funcionario atual;
    if (!funcionario_buscar_id(id, &atual)) {
        mensagem_erro("Funcionario nao encontrado.");
        pausar();
        return;
    }
    if (!ler_sim_nao("Confirma a exclusao do funcionario")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (funcionario_excluir(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Funcionario excluido com sucesso.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void menu_funcionarios(void) {
    for (;;) {
        cabecalho("Gerenciar Funcionarios");
        printf("1 - Cadastrar funcionario\n");
        printf("2 - Consultar funcionarios\n");
        printf("3 - Atualizar funcionario\n");
        printf("4 - Excluir funcionario\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 4);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: cadastrar_funcionario(); break;
            case 2: cabecalho("Funcionarios > Consultar"); listar_funcionarios(); pausar(); break;
            case 3: atualizar_funcionario(); break;
            case 4: excluir_funcionario(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Locacoes                                                           */
/* ------------------------------------------------------------------ */

static void realizar_locacao(void) {
    cabecalho("Locacoes > Realizar Locacao");

    char cpf[MAX_CPF];
    ler_texto("CPF do socio: ", cpf, sizeof(cpf));

    Socio socio;
    if (!socio_buscar_cpf(cpf, &socio)) {
        mensagem_erro("Socio nao cadastrado.");
        if (!ler_sim_nao("Deseja cadastrar o socio agora")) {
            pausar();
            return;
        }
        int novo = cadastrar_socio_fluxo();
        if (novo < 0) {
            pausar();
            return;
        }
        if (!socio_buscar_id(novo, &socio)) {
            mensagem_erro("Falha ao recuperar o socio recem-cadastrado.");
            pausar();
            return;
        }
    }

    if (!socio.ativo) {
        mensagem_erro("O socio esta inativo e nao pode realizar locacoes.");
        pausar();
        return;
    }
    if (socio.bloqueado) {
        mensagem_erro("O socio esta bloqueado e nao pode realizar locacoes.");
        pausar();
        return;
    }

    printf("\nSocio: %s (id %d)\n", socio.nome, socio.id);

    int filme_ids[MAX_RELACOES];
    int quantidades[MAX_RELACOES];
    int total = 0;

    for (;;) {
        printf("\n");
        if (listar_filmes_disponiveis() == 0) {
            break;
        }
        int id = ler_inteiro_livre(
            "\nID do filme (0 conclui, -1 remove filme do carrinho): ");
        if (id == 0) {
            break;
        }
        if (id == -1) {
            if (total == 0) {
                mensagem_aviso("O carrinho esta vazio.");
                continue;
            }
            printf("\nCarrinho atual:\n");
            for (int i = 0; i < total; i++) {
                Filme item;
                if (filme_buscar_id(filme_ids[i], &item)) {
                    printf("  %dx %s (id %d)\n", quantidades[i], item.titulo,
                           filme_ids[i]);
                }
            }
            int remover = ler_inteiro("ID do filme a remover (0 cancela): ", 0, 999999);
            if (remover == 0) {
                continue;
            }
            int indice = -1;
            for (int i = 0; i < total; i++) {
                if (filme_ids[i] == remover) {
                    indice = i;
                    break;
                }
            }
            if (indice < 0) {
                mensagem_erro("O filme nao esta no carrinho.");
                continue;
            }
            for (int i = indice; i < total - 1; i++) {
                filme_ids[i] = filme_ids[i + 1];
                quantidades[i] = quantidades[i + 1];
            }
            total--;
            mensagem_sucesso("Filme removido do carrinho.");
            continue;
        }
        if (id < 0) {
            mensagem_erro("Opcao invalida.");
            continue;
        }
        Filme filme;
        if (!filme_buscar_id(id, &filme)) {
            mensagem_erro("Filme nao encontrado.");
            continue;
        }
        if (!filme.ativo || filme.quantidade_disponivel <= 0) {
            mensagem_erro("Filme indisponivel para locacao.");
            continue;
        }
        int repetido = 0;
        for (int i = 0; i < total; i++) {
            if (filme_ids[i] == id) {
                repetido = 1;
                break;
            }
        }
        if (repetido) {
            mensagem_aviso("Esse filme ja foi adicionado a locacao.");
            continue;
        }
        int quantidade = ler_inteiro("Quantidade de copias: ", 1,
                                     filme.quantidade_disponivel);
        filme_ids[total] = id;
        quantidades[total] = quantidade;
        total++;
        mensagem_sucesso("Filme adicionado ao carrinho.");
        if (total >= MAX_RELACOES) {
            mensagem_aviso("Limite de filmes por locacao atingido.");
            break;
        }
    }

    if (total == 0) {
        mensagem_aviso("Nenhum filme selecionado. Locacao cancelada.");
        pausar();
        return;
    }

    printf("\n--- Resumo da locacao ---\n");
    for (int i = 0; i < total; i++) {
        Filme filme;
        if (filme_buscar_id(filme_ids[i], &filme)) {
            printf("  %dx %s\n", quantidades[i], filme.titulo);
        }
    }

    char sugestao[MAX_DATA];
    data_mais_dias(7, sugestao);
    char data_prevista[MAX_DATA];
    for (;;) {
        char prompt[160];
        snprintf(prompt, sizeof(prompt),
                 "Data prevista de devolucao (AAAA-MM-DD) [%s]: ", sugestao);
        ler_texto(prompt, data_prevista, sizeof(data_prevista));
        if (data_prevista[0] == '\0') {
            snprintf(data_prevista, sizeof(data_prevista), "%s", sugestao);
        }
        if (data_valida(data_prevista)) {
            break;
        }
        mensagem_erro("Data invalida. Use o formato AAAA-MM-DD.");
    }

    if (!ler_sim_nao("Confirma a realizacao da locacao")) {
        mensagem_aviso("Locacao cancelada.");
        pausar();
        return;
    }

    int id_locacao = 0;
    char erro[256];
    if (locacao_realizar(socio.id, g_funcionario_id,
                         filme_ids, quantidades, total, data_prevista,
                         &id_locacao, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Locacao registrada com sucesso.");
        printf("\nComprovante da locacao #%d\n", id_locacao);
        printf("  Socio: %s\n", socio.nome);
        printf("  Devolucao prevista: %s\n", data_prevista);
        for (int i = 0; i < total; i++) {
            Filme filme;
            if (filme_buscar_id(filme_ids[i], &filme)) {
                printf("  %dx %s\n", quantidades[i], filme.titulo);
            }
        }
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void consultar_locacao(void) {
    cabecalho("Locacoes > Consultar");
    if (listar_locacoes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da locacao para ver detalhes (0 volta): ", 0, 999999);
    if (id == 0) {
        return;
    }
    mostrar_detalhes_locacao(id);
    pausar();
}

static void registrar_devolucao(void) {
    cabecalho("Locacoes > Registrar Devolucao");
    if (listar_locacoes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da locacao (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    mostrar_detalhes_locacao(id);
    if (!ler_sim_nao("Confirma a devolucao de todos os filmes")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (locacao_finalizar(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Devolucao registrada e estoque reposto.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void cancelar_locacao(void) {
    cabecalho("Locacoes > Cancelar");
    if (listar_locacoes() == 0) {
        pausar();
        return;
    }
    int id = ler_inteiro("\nID da locacao (0 cancela): ", 0, 999999);
    if (id == 0) {
        return;
    }
    mostrar_detalhes_locacao(id);
    if (!ler_sim_nao("Confirma o cancelamento da locacao")) {
        mensagem_aviso("Operacao cancelada.");
        pausar();
        return;
    }
    char erro[256];
    if (locacao_cancelar(id, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Locacao cancelada e estoque reposto.");
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void menu_locacoes(void) {
    for (;;) {
        cabecalho("Gerenciar Locacoes");
        printf("1 - Realizar locacao\n");
        printf("2 - Consultar locacoes\n");
        printf("3 - Registrar devolucao\n");
        printf("4 - Cancelar locacao\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 4);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: realizar_locacao(); break;
            case 2: consultar_locacao(); break;
            case 3: registrar_devolucao(); break;
            case 4: cancelar_locacao(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Relatorios                                                         */
/* ------------------------------------------------------------------ */

static void exibir_relatorio(void) {
    cabecalho("Relatorios > Filmes Mais Locados");
    LinhaRelatorio linhas[MAX_REGISTROS];
    char erro[256];
    int total = relatorio_filmes_mais_locados(linhas, MAX_REGISTROS, erro, sizeof(erro));
    if (total < 0) {
        mensagem_erro(erro);
        pausar();
        return;
    }
    if (total == 0) {
        mensagem_aviso("Nao existem locacoes registradas para gerar o relatorio.");
        pausar();
        return;
    }

    printf("\n%-5s %-44s %s\n", "Pos", "Filme", "Locacoes");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-5d %-44.44s %d\n", i + 1, linhas[i].titulo,
               linhas[i].quantidade_locacoes);
    }
    printf("------------------------------------------------------------\n");
    printf("Total de filmes distintos: %d\n", total);

    int id = ler_inteiro("\nID do filme para detalhes (0 volta): ", 0, 999999);
    if (id != 0) {
        Filme filme;
        if (!filme_buscar_id(id, &filme)) {
            mensagem_erro("Filme nao encontrado.");
        } else {
            int quantidade = 0;
            for (int i = 0; i < total; i++) {
                if (linhas[i].filme_id == id) {
                    quantidade = linhas[i].quantidade_locacoes;
                    break;
                }
            }
            printf("\nDetalhes do filme:\n");
            printf("  ID........: %d\n", filme.id);
            printf("  Titulo....: %s\n", filme.titulo);
            printf("  Ano.......: %d\n", filme.ano_lancamento);
            printf("  Estoque...: %d/%d (disponivel/total)\n",
                   filme.quantidade_disponivel, filme.quantidade_total);
            printf("  Situacao..: %s\n", filme.ativo ? "Ativo" : "Inativo");
            printf("  Locacoes..: %d\n", quantidade);
            printf("  Generos...: ");
            imprimir_nomes_relacoes(filme.genero_ids, filme.genero_qtd, 1);
            printf("\n  Atores....: ");
            imprimir_nomes_relacoes(filme.ator_ids, filme.ator_qtd, 3);
            printf("\n");
        }
    }
    pausar();
}

static void exportar_relatorio(void) {
    cabecalho("Relatorios > Exportar");
    char caminho[256];
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    char marca[32] = "00000000_000000";
    if (info != NULL) {
        strftime(marca, sizeof(marca), "%Y%m%d_%H%M%S", info);
    }
    snprintf(caminho, sizeof(caminho), "data/relatorio_filmes_mais_locados_%s.txt", marca);

    char erro[256];
    if (relatorio_exportar(caminho, erro, sizeof(erro)) == 0) {
        mensagem_sucesso("Relatorio exportado com sucesso.");
        printf("Arquivo: %s\n", caminho);
    } else {
        mensagem_erro(erro);
    }
    pausar();
}

static void menu_relatorios(void) {
    for (;;) {
        cabecalho("Relatorios");
        printf("1 - Gerar relatorio de filmes mais locados\n");
        printf("2 - Exportar relatorio para arquivo\n");
        printf("0 - Voltar\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 2);
        if (opcao == 0) {
            return;
        }
        switch (opcao) {
            case 1: exibir_relatorio(); break;
            case 2: exportar_relatorio(); break;
            default: break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Login e menu principal                                              */
/* ------------------------------------------------------------------ */

static int login(void) {
    Funcionario lista[MAX_LISTA];
    int total = funcionario_listar(lista, MAX_LISTA);

    if (total == 0) {
        cabecalho("Primeiro Acesso");
        printf("Nenhum funcionario cadastrado.\n");
        printf("Cadastre o primeiro funcionario para utilizar o sistema.\n\n");
        int id = cadastrar_funcionario_fluxo();
        if (id < 0) {
            return 0;
        }
        Funcionario novo;
        if (funcionario_buscar_id(id, &novo)) {
            g_funcionario_id = novo.id;
            snprintf(g_funcionario_nome, sizeof(g_funcionario_nome), "%s", novo.nome);
            return 1;
        }
        return 0;
    }

    for (;;) {
        cabecalho("Identificacao");
        printf("Selecione o funcionario:\n\n");
        for (int i = 0; i < total; i++) {
            printf("  %d - %s\n", lista[i].id, lista[i].nome);
        }
        int id = ler_inteiro("\nID do funcionario (0 para sair): ", 0, 999999);
        if (id == 0) {
            return 0;
        }
        Funcionario escolhido;
        if (funcionario_buscar_id(id, &escolhido)) {
            g_funcionario_id = escolhido.id;
            snprintf(g_funcionario_nome, sizeof(g_funcionario_nome), "%s", escolhido.nome);
            return 1;
        }
        mensagem_erro("Funcionario nao encontrado.");
        pausar();
    }
}

void aplicacao_executar(void) {
    if (!login()) {
        limpar_tela();
        printf("Encerrando o sistema.\n");
        return;
    }

    for (;;) {
        cabecalho("Menu Principal");
        printf("1  - Gerenciar Filmes\n");
        printf("2  - Gerenciar Generos\n");
        printf("3  - Gerenciar Categorias\n");
        printf("4  - Gerenciar Atores\n");
        printf("5  - Gerenciar Socios\n");
        printf("6  - Gerenciar Funcionarios\n");
        printf("7  - Realizar Locacao / Locacoes\n");
        printf("8  - Relatorios\n");
        printf("0  - Sair\n");
        int opcao = ler_inteiro("\nOpcao: ", 0, 8);
        switch (opcao) {
            case 0:
                limpar_tela();
                printf("Ate logo!\n");
                return;
            case 1: menu_filmes(); break;
            case 2: menu_generos(); break;
            case 3: menu_categorias(); break;
            case 4: menu_atores(); break;
            case 5: menu_socios(); break;
            case 6: menu_funcionarios(); break;
            case 7: menu_locacoes(); break;
            case 8: menu_relatorios(); break;
            default: break;
        }
    }
}
