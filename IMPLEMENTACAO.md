# Implementação — Sistema de Videolocadora

Aplicação de terminal escrita em **C11 nativo**, sem dependências externas, com
persistência em **arquivos texto locais** manipulados com a API padrão de
arquivos do C (`fopen`, `fgets`, `fprintf`, `fclose`). O build é controlado por
`Makefile`.

O sistema implementa os casos de uso UC-01 a UC-07 descritos no `README.md`,
bem como os fluxos alternativos e regras de negócio compatíveis com a
modelagem apresentada.

---

## Como compilar e executar

```bash
make          # compila em bin/program
make run      # compila e executa
make clean    # remove objetos e binário
make reset    # remove objetos, binário e o diretório data/
```

No primeiro acesso não existe funcionário cadastrado; o sistema solicita o
cadastro do primeiro funcionário. Nas execuções seguintes, o funcionário é
identificado por ID (pré-condição de autenticação dos casos de uso).

Os arquivos de dados são criados automaticamente em `data/`.

---

## Estrutura do projeto

```text
Makefile
src/
├── main.c            ponto de entrada
├── menu.c/.h         interface de terminal e navegação
├── modelo.h          estruturas do domínio
├── persistencia.c/.h leitura/escrita dos arquivos e listas dinâmicas
├── util.c/.h         entrada, validação, datas, mensagens e cores
├── genero.c/.h       UC-02
├── categoria.c/.h    UC-03
├── ator.c/.h         UC-04
├── filme.c/.h        UC-01
├── socio.c/.h        UC-06
├── funcionario.c/.h  cadastro/autenticação do operador
├── locacao.c/.h      UC-07
└── relatorio.c/.h    UC-05
```

Cada módulo de entidade expõe operações de listar, buscar, criar, atualizar e
excluir, além das verificações de integridade necessárias.

---

## Persistência

- Um registro por linha; campos separados por `|`.
- O identificador é o primeiro campo e é gerado como `maior id + 1`.
- Entradas do usuário são higienizadas para não introduzir o separador.
- Arquivos em `data/`:

| Arquivo | Conteúdo |
|---|---|
| `generos.dat` | `id\|nome\|descricao` |
| `categorias.dat` | `id\|nome\|descricao` |
| `atores.dat` | `id\|nome\|data_nascimento` |
| `filmes.dat` | `id\|titulo\|ano\|quantidade_total\|quantidade_disponivel\|ativo` |
| `socios.dat` | `id\|nome\|cpf\|telefone\|email\|endereco\|ativo\|bloqueado` |
| `funcionarios.dat` | `id\|nome\|cpf\|telefone\|email` |
| `locacoes.dat` | `id\|socio_id\|funcionario_id\|data_locacao\|data_prevista\|status` |
| `itens.dat` | `id\|locacao_id\|filme_id\|quantidade` |
| `filme_genero.dat` | `filme_id\|genero_id` |
| `filme_categoria.dat` | `filme_id\|categoria_id` |
| `filme_ator.dat` | `filme_id\|ator_id` |

As relações N:N são mantidas em arquivos próprios, como tabelas de ligação.
Os relatórios exportados são gravados em
`data/relatorio_filmes_mais_locados_AAAAMMDD_HHMMSS.txt`.

---

## Casos de uso implementados

### UC-01 — Gerenciar Filmes
Cadastro, consulta, atualização e exclusão. Título obrigatório e único;
quantidade total não negativa; disponibilidade nunca negativa nem superior ao
total. Gêneros, categorias e atores são associados por múltipla seleção.
Filmes podem ser ativados/inativados (máquina de estados ME-02). A exclusão é
bloqueada quando existem locações registradas.

### UC-02 — Gerenciar Gêneros
CRUD com nome obrigatório e único. A consulta mostra os filmes associados.
Exclusão bloqueada enquanto houver filmes vinculados.

### UC-03 — Gerenciar Categorias
Mesmo comportamento de gêneros, com vínculo `filme_categoria`.

### UC-04 — Gerenciar Atores
CRUD com nome obrigatório e único e data de nascimento opcional validada.
A consulta mostra os filmes em que o ator participa. Exclusão bloqueada quando
associado a filmes.

### UC-05 — Emitir Relatório de Filmes Mais Locados
Agrupa os itens das locações por filme, soma as quantidades locadas e ordena de
forma decrescente; empates são ordenados por título. Locações canceladas não
entram no cálculo. O relatório pode ser exibido, detalhado por filme e
exportado para arquivo texto.

### UC-06 — Gerenciar Sócios
CRUD com nome obrigatório e CPF único. Consulta mostra dados cadastrais,
situação e histórico de locações. O sócio pode ser ativado, inativado,
bloqueado ou desbloqueado. Sócios inativos ou bloqueados não realizam novas
locações. A reativação é impedida quando há locações pendentes. A exclusão é
bloqueada quando existe histórico, preservando as locações.

### UC-07 — Realizar Locação
Identificação do sócio por CPF, validação de situação, seleção de um ou mais
filmes, conferência de disponibilidade, resumo, confirmação e registro.
O carrinho permite remover filmes. A quantidade total de cópias é decrementada
na confirmação e reposta em devolução/cancelamento.

Menu de locações também oferece consulta, devolução (status `Finalizada`) e
cancelamento (status `Cancelada`), com reposição de estoque.

---

## Regras e decisões de implementação

- **Consistência de estoque:** antes de gravar, todos os filmes e quantidades
  são validados. O arquivo de filmes é gravado primeiro; se o registro da
  locação ou dos itens falhar, o estoque anterior é restaurado. Assim não fica
  uma locação registrada sem a baixa correspondente.
- **Status de locação:** `EmAndamento` na confirmação; `Finalizada` na
  devolução; `Cancelada` no cancelamento. O código também aceita `Confirmada`
  para devolução/cancelamento, conforme a máquina de estados ME-01.
- **Relatório:** conta todas as locações cujo status não seja `Cancelada`,
  somando `ItemLocacao.quantidade`.
- **Integridade referencial:** gêneros, categorias e atores associados não são
  excluídos; filmes, sócios e funcionários com histórico de locações também
  não são excluídos.
- **Identificação:** filme por título, gênero/categoria/ator por nome, sócio e
  funcionário por CPF.
- **Datas:** formato `AAAA-MM-DD`, com validação de calendário; a devolução
  prevista não pode ser anterior à data atual.
- **Autenticação:** o operador seleciona um funcionário cadastrado; toda
  locação registra o funcionário responsável.

---

## Menu principal

```text
1 - Gerenciar Filmes
2 - Gerenciar Gêneros
3 - Gerenciar Categorias
4 - Gerenciar Atores
5 - Gerenciar Sócios
6 - Gerenciar Funcionários
7 - Realizar Locação / Locações
8 - Relatórios
0 - Sair
```

---

## Roteiro rápido de teste manual

1. Execute `make run` e cadastre o primeiro funcionário.
2. Cadastre um gênero, uma categoria e um ator.
3. Cadastre um sócio com CPF.
4. Cadastre um filme informando quantidade de cópias e relações.
5. Realize uma locação pelo CPF do sócio, adicionando um filme.
6. Consulte o filme e observe a disponibilidade reduzida.
7. Gere o relatório e exporte-o.
8. Registre a devolução e confirme a reposição do estoque.
9. Cancele uma locação e confirme que ela não aparece no relatório.

---

## Limitações conhecidas

- Aplicação local de usuário único; não há controle de concorrência ou locks.
- A persistência é textual e sequencial, adequada ao exercício, não um SGBD.
- Não há devolução individual por cópia nem cálculo de multas (itens listados
  como extensões no próprio `README.md`).
