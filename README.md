# Exercício — Sistema de Videolocadora

## 1. Descrição do sistema

Sistema destinado ao gerenciamento de uma videolocadora, permitindo o controle de filmes, gêneros, categorias, atores, sócios e locações.

O sistema será utilizado por funcionários, responsáveis pela administração e manutenção dos dados, e por sócios, que utilizam os serviços da videolocadora.

### 1.1. Objetivos

- Manter o cadastro de filmes disponíveis na videolocadora.
- Organizar filmes por gêneros e categorias.
- Manter o cadastro de atores.
- Gerenciar os sócios cadastrados.
- Registrar e controlar as locações.
- Emitir relatórios dos filmes mais locados.

---

## 2. Atores

| Ator | Descrição |
|:---:|:---|
| Sócio | Usuário que utiliza os serviços da videolocadora e participa das operações de locação. |
| Funcionário | Usuário responsável pela administração e manutenção do sistema, incluindo cadastros, gerenciamento de sócios e operações de locação. |

### 2.1. Responsabilidades

**Sócio**
- Solicitar a locação de filmes.
- Participar da operação de locação.

**Funcionário**
- Gerenciar o acervo de filmes.
- Gerenciar gêneros, categorias e atores.
- Gerenciar o cadastro de sócios.
- Registrar locações.
- Emitir relatórios.

---

## 3. Casos de uso

### 3.1. Relação de casos de uso

| ID | Caso de uso | Ator principal |
|:---:|:---|:---:|
| UC-01 | Gerenciar Filmes | Funcionário |
| UC-02 | Gerenciar Gêneros | Funcionário |
| UC-03 | Gerenciar Categorias | Funcionário |
| UC-04 | Gerenciar Atores | Funcionário |
| UC-05 | Emitir Relatório de Filmes Mais Locados | Funcionário |
| UC-06 | Gerenciar Sócios | Funcionário |
| UC-07 | Realizar Locação | Funcionário |

---

# 4. Especificação dos casos de uso

## UC-01 — Gerenciar Filmes

| Campo | Descrição |
|:---|:---|
| Nome | Gerenciar Filmes |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite cadastrar, consultar, atualizar e excluir filmes no sistema da videolocadora. |
| Pré-condição | Funcionário autenticado no sistema. |
| Pós-condição | Os dados do filme são persistidos no sistema após uma operação realizada com sucesso. |

### 4.1.1. Fluxo principal — Cadastrar filme

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de cadastrar filme. | |
| | 2. Apresenta a interface de cadastro. |
| 3. Informa o nome do filme. | |
| 4. Informa a quantidade de cópias disponíveis. | |
| 5. Confirma o cadastro. | |
| | 6. Valida os dados informados. |
| | 7. Verifica se o filme já está cadastrado. |
| | 8. Registra o filme no banco de dados. |
| | 9. Apresenta mensagem de sucesso. |

### 4.1.2. Fluxo alternativo 1 — Cancelar cadastro

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Durante o cadastro, seleciona a opção cancelar. | |
| | 2. Solicita confirmação do cancelamento, caso existam dados preenchidos. |
| 3. Confirma o cancelamento. | |
| | 4. Descarta os dados não salvos. |
| | 5. Retorna à tela anterior. |

### 4.1.3. Fluxo de exceção 1 — Filme já cadastrado

| Ações do ator | Ações do sistema |
|:---|:---|
| | 1. Identifica que o filme já está cadastrado. |
| | 2. Informa que não é possível realizar o cadastro duplicado. |
| 3. Corrige os dados ou cancela a operação. | |
| | 4. Retorna à etapa de preenchimento ou encerra a operação. |

### 4.1.4. Fluxo de exceção 2 — Dados inválidos

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Informa dados inválidos ou deixa campos obrigatórios vazios. | |
| 2. Confirma o cadastro. | |
| | 3. Identifica os campos inválidos. |
| | 4. Apresenta mensagens indicando os problemas encontrados. |
| 3. Corrige os dados informados. | |
| | 5. Permite uma nova tentativa de cadastro. |

### 4.1.5. Regras de negócio

- O nome do filme é obrigatório.
- A quantidade de cópias deve ser um número inteiro não negativo.
- Um filme não pode ser cadastrado mais de uma vez, conforme o critério de identificação definido pelo sistema.
- O cadastro só pode ser concluído quando os dados obrigatórios forem válidos.

---

## UC-02 — Gerenciar Gêneros

| Campo | Descrição |
|:---|:---|
| Nome | Gerenciar Gêneros |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite cadastrar, consultar, atualizar e excluir gêneros cinematográficos utilizados na classificação dos filmes. |
| Pré-condição | Funcionário autenticado no sistema. |
| Pós-condição | Os dados do gênero são persistidos, atualizados ou removidos conforme a operação realizada. |

### 4.2.1. Fluxo principal — Cadastrar gênero

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de cadastrar gênero. | |
| | 2. Apresenta a interface de cadastro. |
| 3. Informa o nome do gênero. | |
| 4. Informa uma descrição, caso aplicável. | |
| 5. Confirma o cadastro. | |
| | 6. Valida os dados informados. |
| | 7. Verifica se já existe um gênero com o mesmo nome. |
| | 8. Registra o gênero no banco de dados. |
| | 9. Apresenta mensagem de sucesso. |

### 4.2.2. Fluxo alternativo 1 — Consultar gêneros

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de consultar gêneros. | |
| | 2. Recupera os gêneros cadastrados. |
| | 3. Apresenta a lista de gêneros. |
| 4. Seleciona um gênero específico. | |
| | 5. Apresenta os dados do gênero selecionado. |

### 4.2.3. Fluxo alternativo 2 — Atualizar gênero

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um gênero cadastrado. | |
| | 2. Apresenta os dados atuais do gênero. |
| 3. Altera as informações desejadas. | |
| 4. Confirma a atualização. | |
| | 5. Valida os novos dados. |
| | 6. Atualiza o registro no banco de dados. |
| | 7. Apresenta mensagem de sucesso. |

### 4.2.4. Fluxo alternativo 3 — Excluir gênero

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um gênero cadastrado. | |
| 2. Solicita a exclusão. | |
| | 3. Verifica se existem filmes associados ao gênero. |
| | 4. Solicita confirmação da exclusão, caso seja permitida. |
| 3. Confirma a exclusão. | |
| | 5. Remove o registro do banco de dados. |
| | 6. Apresenta mensagem de sucesso. |

### 4.2.5. Fluxo de exceção 1 — Gênero já cadastrado

| Ações do ator | Ações do sistema |
|:---|:---|
| | 1. Identifica que já existe um gênero com o mesmo nome. |
| | 2. Informa que o gênero não pode ser cadastrado novamente. |
| 3. Corrige os dados ou cancela a operação. | |
| | 4. Retorna à etapa de preenchimento ou encerra a operação. |

### 4.2.6. Fluxo de exceção 2 — Gênero associado a filmes

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a exclusão de um gênero. | |
| | 2. Identifica que existem filmes associados ao gênero. |
| | 3. Informa que a exclusão não pode ser realizada. |
| 4. Cancela a exclusão. | |
| | 4. Mantém o gênero cadastrado no sistema. |

### 4.2.7. Regras de negócio

- O nome do gênero é obrigatório.
- Não deve ser permitido cadastrar gêneros duplicados.
- Um gênero pode estar associado a vários filmes.
- Um gênero associado a filmes não deve ser excluído enquanto existirem associações.
- A atualização não pode gerar duplicidade de nomes.

---

## UC-03 — Gerenciar Categorias

| Campo | Descrição |
|:---|:---|
| Nome | Gerenciar Categorias |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite cadastrar, consultar, atualizar e excluir categorias utilizadas para classificar e organizar os filmes da videolocadora. |
| Pré-condição | Funcionário autenticado no sistema. |
| Pós-condição | Os dados da categoria são persistidos, atualizados ou removidos conforme a operação realizada. |

### 4.3.1. Fluxo principal — Cadastrar categoria

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de cadastrar categoria. | |
| | 2. Apresenta a interface de cadastro. |
| 3. Informa o nome da categoria. | |
| 4. Informa uma descrição, caso aplicável. | |
| 5. Confirma o cadastro. | |
| | 6. Valida os dados informados. |
| | 7. Verifica se a categoria já está cadastrada. |
| | 8. Registra a categoria no banco de dados. |
| | 9. Apresenta mensagem de sucesso. |

### 4.3.2. Fluxo alternativo 1 — Consultar categorias

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de consultar categorias. | |
| | 2. Recupera as categorias cadastradas. |
| | 3. Apresenta a lista de categorias. |
| 4. Seleciona uma categoria específica. | |
| | 5. Apresenta os dados da categoria selecionada. |

### 4.3.3. Fluxo alternativo 2 — Atualizar categoria

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona uma categoria cadastrada. | |
| | 2. Apresenta os dados atuais da categoria. |
| 3. Altera as informações desejadas. | |
| 4. Confirma a atualização. | |
| | 5. Valida os novos dados. |
| | 6. Atualiza o registro no banco de dados. |
| | 7. Apresenta mensagem de sucesso. |

### 4.3.4. Fluxo alternativo 3 — Excluir categoria

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona uma categoria cadastrada. | |
| 2. Solicita a exclusão. | |
| | 3. Verifica se existem filmes associados à categoria. |
| | 4. Solicita confirmação da exclusão, caso seja permitida. |
| 3. Confirma a exclusão. | |
| | 5. Remove o registro do banco de dados. |
| | 6. Apresenta mensagem de sucesso. |

### 4.3.5. Fluxo de exceção 1 — Categoria já cadastrada

| Ações do ator | Ações do sistema |
|:---|:---|
| | 1. Identifica que já existe uma categoria com o mesmo nome. |
| | 2. Informa que a categoria não pode ser cadastrada novamente. |
| 3. Corrige os dados ou cancela a operação. | |
| | 4. Retorna à etapa de preenchimento ou encerra a operação. |

### 4.3.6. Fluxo de exceção 2 — Categoria associada a filmes

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a exclusão de uma categoria. | |
| | 2. Identifica que existem filmes associados à categoria. |
| | 3. Informa que a exclusão não pode ser realizada. |
| 4. Cancela a exclusão. | |
| | 5. Mantém a categoria cadastrada no sistema. |

### 4.3.7. Regras de negócio

- O nome da categoria é obrigatório.
- Não deve ser permitido cadastrar categorias duplicadas.
- Uma categoria pode estar associada a vários filmes.
- Uma categoria associada a filmes não deve ser excluída enquanto existirem associações.
- A atualização não pode gerar duplicidade de nomes.

---

## UC-04 — Gerenciar Atores

| Campo | Descrição |
|:---|:---|
| Nome | Gerenciar Atores |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite cadastrar, consultar, atualizar e excluir atores que participam dos filmes cadastrados na videolocadora. |
| Pré-condição | Funcionário autenticado no sistema. |
| Pós-condição | Os dados do ator são persistidos, atualizados ou removidos conforme a operação realizada. |

### 4.4.1. Fluxo principal — Cadastrar ator

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de cadastrar ator. | |
| | 2. Apresenta a interface de cadastro. |
| 3. Informa o nome do ator. | |
| 4. Informa os demais dados solicitados pelo sistema. | |
| 5. Confirma o cadastro. | |
| | 6. Valida os dados informados. |
| | 7. Verifica se o ator já está cadastrado. |
| | 8. Registra o ator no banco de dados. |
| | 9. Apresenta mensagem de sucesso. |

### 4.4.2. Fluxo alternativo 1 — Consultar atores

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de consultar atores. | |
| | 2. Recupera os atores cadastrados. |
| | 3. Apresenta a lista de atores. |
| 4. Seleciona um ator específico. | |
| | 5. Apresenta os dados do ator selecionado. |
| 5. Solicita a consulta dos filmes relacionados ao ator. | |
| | 6. Apresenta os filmes associados ao ator, caso existam. |

### 4.4.3. Fluxo alternativo 2 — Atualizar ator

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um ator cadastrado. | |
| | 2. Apresenta os dados atuais do ator. |
| 3. Altera as informações desejadas. | |
| 4. Confirma a atualização. | |
| | 5. Valida os novos dados. |
| | 6. Atualiza o registro no banco de dados. |
| | 7. Apresenta mensagem de sucesso. |

### 4.4.4. Fluxo alternativo 3 — Excluir ator

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um ator cadastrado. | |
| 2. Solicita a exclusão. | |
| | 3. Verifica se existem filmes associados ao ator. |
| | 4. Solicita confirmação da exclusão, caso seja permitida. |
| 3. Confirma a exclusão. | |
| | 5. Remove o registro do banco de dados. |
| | 6. Apresenta mensagem de sucesso. |

### 4.4.5. Fluxo de exceção 1 — Ator já cadastrado

| Ações do ator | Ações do sistema |
|:---|:---|
| | 1. Identifica que o ator já está cadastrado, conforme o critério de identificação adotado. |
| | 2. Informa que não é possível realizar o cadastro duplicado. |
| 3. Corrige os dados ou cancela a operação. | |
| | 4. Retorna à etapa de preenchimento ou encerra a operação. |

### 4.4.6. Fluxo de exceção 2 — Ator associado a filmes

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a exclusão de um ator. | |
| | 2. Identifica que existem filmes associados ao ator. |
| | 3. Informa que a exclusão não pode ser realizada sem tratar as associações existentes. |
| 4. Cancela a exclusão. | |
| | 5. Mantém o ator cadastrado no sistema. |

### 4.4.7. Regras de negócio

- O nome do ator é obrigatório.
- O sistema deve possuir um critério para identificar atores já cadastrados.
- Um ator pode estar associado a vários filmes.
- Um filme pode possuir vários atores associados.
- Um ator associado a filmes não deve ser excluído enquanto existirem associações.

---

## UC-05 — Emitir Relatório de Filmes Mais Locados

| Campo | Descrição |
|:---|:---|
| Nome | Emitir Relatório de Filmes Mais Locados |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite gerar um relatório contendo os filmes com maior quantidade de locações registradas na videolocadora. |
| Pré-condição | Funcionário autenticado no sistema e existência de registros de locações. |
| Pós-condição | Relatório gerado e apresentado ao funcionário. |

### 4.5.1. Fluxo principal — Gerar relatório

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de emitir relatório de filmes mais locados. | |
| | 2. Apresenta a interface de emissão do relatório. |
| 3. Solicita a geração do relatório. | |
| | 4. Consulta os registros de locações no banco de dados. |
| | 5. Agrupa os registros por filme. |
| | 6. Calcula a quantidade de locações de cada filme. |
| | 7. Ordena os filmes pela quantidade de locações, em ordem decrescente. |
| | 8. Apresenta o relatório ao funcionário. |

### 4.5.2. Fluxo alternativo 1 — Consultar detalhes de um filme

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um filme apresentado no relatório. | |
| | 2. Consulta os dados do filme selecionado. |
| | 3. Apresenta as informações do filme e sua quantidade de locações. |
| 4. Retorna ao relatório. | |
| | 5. Apresenta novamente a listagem de filmes mais locados. |

### 4.5.3. Fluxo alternativo 2 — Exportar relatório

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de exportar relatório. | |
| | 2. Apresenta os formatos de exportação disponíveis. |
| 3. Seleciona o formato desejado. | |
| | 4. Gera o arquivo com os dados do relatório. |
| | 5. Disponibiliza o arquivo para o funcionário. |

### 4.5.4. Fluxo de exceção 1 — Não existem registros de locações

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a geração do relatório. | |
| | 2. Consulta os registros de locações. |
| | 3. Identifica que não existem locações registradas. |
| | 4. Informa que não existem dados suficientes para gerar o relatório. |
| 2. Encerra a operação. | |

### 4.5.5. Fluxo de exceção 2 — Falha na consulta dos dados

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a geração do relatório. | |
| | 2. Tenta consultar os registros de locações. |
| | 3. Identifica uma falha na consulta dos dados. |
| | 4. Informa que não foi possível gerar o relatório. |
| 2. Solicita uma nova tentativa ou encerra a operação. | |

### 4.5.6. Regras de negócio

- O relatório deve apresentar os filmes em ordem decrescente de quantidade de locações.
- A quantidade de locações deve ser calculada a partir dos registros existentes.
- Filmes com a mesma quantidade de locações devem possuir o mesmo critério de classificação.
- O relatório deve apresentar, no mínimo, o nome do filme e a quantidade de locações.
- A exportação do relatório é uma funcionalidade complementar, caso seja implementada.

---

## UC-06 — Gerenciar Sócios

| Campo | Descrição |
|:---|:---|
| Nome | Gerenciar Sócios |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Nenhum |
| Resumo | Permite cadastrar, consultar, atualizar e excluir ou inativar os sócios da videolocadora. |
| Pré-condição | Funcionário autenticado no sistema. |
| Pós-condição | Os dados do sócio são persistidos, atualizados ou alterados conforme a operação realizada. |

### 4.6.1. Fluxo principal — Cadastrar sócio

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de cadastrar sócio. | |
| | 2. Apresenta a interface de cadastro. |
| 3. Informa o nome do sócio. | |
| 4. Informa os demais dados solicitados pelo sistema. | |
| 5. Confirma o cadastro. | |
| | 6. Valida os dados informados. |
| | 7. Verifica se o sócio já está cadastrado. |
| | 8. Registra o sócio no banco de dados. |
| | 9. Apresenta mensagem de sucesso. |

### 4.6.2. Fluxo alternativo 1 — Consultar sócio

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de consultar sócios. | |
| | 2. Apresenta os critérios de pesquisa disponíveis. |
| 3. Informa os dados para localizar o sócio. | |
| | 4. Realiza a consulta no banco de dados. |
| | 5. Apresenta os resultados encontrados. |
| 6. Seleciona um sócio específico. | |
| | 7. Apresenta os dados cadastrais do sócio. |

### 4.6.3. Fluxo alternativo 2 — Atualizar sócio

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um sócio cadastrado. | |
| | 2. Apresenta os dados atuais do sócio. |
| 3. Altera as informações desejadas. | |
| 4. Confirma a atualização. | |
| | 5. Valida os novos dados. |
| | 6. Atualiza o registro no banco de dados. |
| | 7. Apresenta mensagem de sucesso. |

### 4.6.4. Fluxo alternativo 3 — Excluir ou inativar sócio

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um sócio cadastrado. | |
| 2. Solicita a exclusão ou inativação. | |
| | 3. Verifica se existem locações associadas ao sócio. |
| | 4. Verifica se existem locações pendentes. |
| | 5. Apresenta as opções permitidas para o cadastro. |
| 3. Confirma a operação. | |
| | 6. Executa a exclusão ou inativação conforme as regras do sistema. |
| | 7. Apresenta mensagem de sucesso. |

### 4.6.5. Fluxo de exceção 1 — Sócio já cadastrado

| Ações do ator | Ações do sistema |
|:---|:---|
| | 1. Identifica que já existe um sócio com o mesmo identificador. |
| | 2. Informa que o cadastro não pode ser duplicado. |
| 3. Corrige os dados ou cancela a operação. | |
| | 4. Retorna à etapa de preenchimento ou encerra a operação. |

### 4.6.6. Fluxo de exceção 2 — Sócio com locações pendentes

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Solicita a exclusão de um sócio. | |
| | 2. Identifica que existem locações pendentes associadas ao sócio. |
| | 3. Informa que não é possível excluir o cadastro enquanto existirem pendências. |
| 4. Cancela a exclusão. | |
| | 4. Mantém o cadastro do sócio no sistema. |

### 4.6.7. Regras de negócio

- O nome do sócio é obrigatório.
- Cada sócio deve possuir um identificador único.
- Não deve ser permitido cadastrar sócios duplicados.
- O sistema deve manter o histórico de locações realizadas por cada sócio.
- Sócios com locações pendentes não devem ser excluídos.
- A inativação de um sócio deve impedir novas locações, caso essa restrição seja adotada pelo sistema.

---

## UC-07 — Realizar Locação

| Campo | Descrição |
|:---|:---|
| Nome | Realizar Locação |
| Caso de uso geral | Não se aplica |
| Ator principal | Funcionário |
| Atores secundários | Sócio |
| Resumo | Permite registrar a locação de um ou mais filmes para um sócio da videolocadora. |
| Pré-condição | Funcionário autenticado, sócio cadastrado e filmes disponíveis para locação. |
| Pós-condição | Locação registrada no sistema e quantidade de cópias disponíveis atualizada. |

### 4.7.1. Fluxo principal — Realizar locação

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona a opção de realizar locação. | |
| | 2. Apresenta a interface de locação. |
| 3. Informa ou seleciona o sócio. | |
| | 4. Consulta os dados do sócio. |
| | 5. Apresenta os dados do sócio selecionado. |
| 6. Seleciona os filmes desejados. | |
| | 7. Consulta a disponibilidade dos filmes. |
| | 8. Apresenta os filmes disponíveis para locação. |
| 9. Confirma os filmes selecionados. | |
| | 10. Apresenta o resumo da locação. |
| 11. Confirma a realização da locação. | |
| | 12. Registra a locação no banco de dados. |
| | 13. Atualiza a quantidade de cópias disponíveis de cada filme. |
| | 14. Apresenta a confirmação da operação. |

### 4.7.2. Fluxo alternativo 1 — Adicionar outro filme

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Durante a seleção dos filmes, solicita adicionar outro filme. | |
| | 2. Apresenta novamente a lista de filmes disponíveis. |
| 3. Seleciona outro filme. | |
| | 4. Verifica a disponibilidade do filme selecionado. |
| | 5. Adiciona o filme à lista de locação. |
| | 6. Atualiza o resumo da locação. |
| 4. Continua a operação. | |
| | 7. Retorna ao fluxo principal na etapa de confirmação dos filmes. |

### 4.7.3. Fluxo alternativo 2 — Remover filme da locação

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um filme na lista de locação. | |
| 2. Solicita a remoção do filme. | |
| | 3. Remove o filme da lista de locação. |
| | 4. Atualiza o resumo da operação. |
| | 5. Retorna à interface de seleção dos filmes. |

### 4.7.4. Fluxo alternativo 3 — Cancelar locação

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Durante a realização da locação, seleciona a opção cancelar. | |
| | 2. Solicita confirmação do cancelamento. |
| 2. Confirma o cancelamento. | |
| | 3. Descarta os dados da operação não concluída. |
| | 4. Retorna à tela anterior. |

### 4.7.5. Fluxo de exceção 1 — Sócio não cadastrado

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Informa os dados do sócio. | |
| | 2. Realiza a consulta no banco de dados. |
| | 3. Não encontra um sócio correspondente. |
| | 4. Informa que o sócio não está cadastrado. |
| 2. Solicita o encerramento da operação ou o cadastro do sócio. | |
| | 5. Encerra a tentativa de locação ou redireciona para o cadastro de sócios. |

### 4.7.6. Fluxo de exceção 2 — Filme indisponível

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Seleciona um filme para locação. | |
| | 2. Consulta a quantidade de cópias disponíveis. |
| | 3. Identifica que não existem cópias disponíveis. |
| | 4. Informa que o filme não pode ser locado no momento. |
| 2. Seleciona outro filme ou remove o filme indisponível da operação. | |
| | 5. Atualiza a lista de filmes selecionados. |

### 4.7.7. Fluxo de exceção 3 — Sócio com restrição para locação

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Informa o sócio para realizar a locação. | |
| | 2. Consulta a situação cadastral do sócio. |
| | 3. Identifica que o sócio possui alguma restrição que impede a locação. |
| | 4. Informa que a operação não pode ser realizada. |
| 2. Encerra a operação. | |

### 4.7.8. Fluxo de exceção 4 — Falha ao registrar locação

| Ações do ator | Ações do sistema |
|:---|:---|
| 1. Confirma a realização da locação. | |
| | 2. Tenta registrar a locação no banco de dados. |
| | 3. Identifica uma falha durante o registro. |
| | 4. Informa que não foi possível concluir a operação. |
| | 5. Garante que os dados da locação e as quantidades de cópias não fiquem parcialmente atualizados. |
| 2. Solicita uma nova tentativa ou encerra a operação. | |

### 4.7.9. Regras de negócio

- Apenas sócios cadastrados e habilitados podem realizar locações.
- Um filme só pode ser locado quando existir pelo menos uma cópia disponível.
- Uma locação pode conter um ou mais filmes.
- A quantidade disponível deve ser decrementada após a confirmação da locação.
- A locação deve possuir um registro próprio, com identificação do sócio e dos filmes locados.
- A operação deve garantir a consistência dos dados: não pode existir uma locação registrada sem a correspondente atualização do estoque.
- A quantidade de cópias disponíveis nunca pode ser negativa.

---

# 5. Diagrama de casos de uso

O diagrama representa os atores externos e suas associações com as funcionalidades oferecidas pelo sistema.

```mermaid
flowchart LR
    subgraph Esquerda[" "]
        direction TB
        Socio((Sócio))
    end

    subgraph Centro["Sistema de Videolocadora"]
        direction TB
        UC1([Gerenciar Filmes])
        UC2([Gerenciar Gêneros])
        UC3([Gerenciar Categorias])
        UC4([Gerenciar Atores])
        UC5([Emitir Relatório de Filmes Mais Locados])
        UC6([Gerenciar Sócios])
        UC7([Realizar Locação])
    end

    subgraph Direita[" "]
        direction TB
        Funcionario((Funcionário))
    end

    Socio --- UC7

    Funcionario --- UC1
    Funcionario --- UC2
    Funcionario --- UC3
    Funcionario --- UC4
    Funcionario --- UC5
    Funcionario --- UC6
    Funcionario --- UC7

    style Esquerda fill:none,stroke:none
    style Direita fill:none,stroke:none
```

---

# 6. Considerações finais

A modelagem apresentada descreve as principais funcionalidades do sistema de videolocadora, identificando os atores envolvidos, suas responsabilidades e os comportamentos esperados de cada funcionalidade.

Os casos de uso servem como especificação para o desenvolvimento do sistema, permitindo compreender as interações entre os usuários e as funcionalidades, além de estabelecer condições necessárias para a execução das operações.

# Diagramas de Classes — Sistema de Videolocadora

## 1. Introdução

Os diagramas de classes representam a estrutura estática do sistema, identificando as classes, seus atributos, métodos e relacionamentos.

A modelagem foi construída a partir dos casos de uso definidos anteriormente.

Os principais elementos do sistema são:

- **Filme:** representa os filmes disponíveis no acervo.
- **Gênero:** representa os gêneros cinematográficos.
- **Categoria:** representa as categorias de classificação dos filmes.
- **Ator:** representa os profissionais que participam dos filmes.
- **Sócio:** representa os clientes cadastrados na videolocadora.
- **Funcionário:** representa os responsáveis pela administração do sistema.
- **Locação:** representa uma operação de locação realizada por um sócio.
- **ItemLocacao:** representa cada filme incluído em uma locação.

---

# 2. Diagrama de Classes Geral

Este diagrama apresenta a estrutura principal do sistema e os relacionamentos entre suas classes.

```mermaid
classDiagram
    direction TB

    class Filme {
        -int id
        -String titulo
        -int anoLancamento
        -int quantidadeTotal
        -int quantidadeDisponivel
        +possuiDisponibilidade() bool
        +baixarDisponibilidade(int quantidade) void
        +reporDisponibilidade(int quantidade) void
    }

    class Genero {
        -int id
        -String nome
        -String descricao
    }

    class Categoria {
        -int id
        -String nome
        -String descricao
    }

    class Ator {
        -int id
        -String nome
        -Date dataNascimento
    }

    class Socio {
        -int id
        -String nome
        -String cpf
        -String telefone
        -String email
        -String endereco
        -bool ativo
        +podeRealizarLocacao() bool
    }

    class Funcionario {
        -int id
        -String nome
        -String cpf
        -String telefone
        -String email
    }

    class Locacao {
        -int id
        -Date dataLocacao
        -Date dataPrevistaDevolucao
        -String status
        +adicionarItem(ItemLocacao item) void
        +removerItem(ItemLocacao item) void
        +finalizar() void
        +cancelar() void
    }

    class ItemLocacao {
        -int id
        -int quantidade
    }

    Filme "*" -- "*" Genero : possui
    Filme "*" -- "*" Categoria : classificado em
    Filme "*" -- "*" Ator : possui elenco

    Socio "1" -- "0..*" Locacao : realiza
    Funcionario "1" -- "0..*" Locacao : registra

    Locacao "1" *-- "1..*" ItemLocacao : contém
    ItemLocacao "*" --> "1" Filme : referencia
```

### 2.1. Relacionamentos

| Relacionamento | Cardinalidade | Descrição |
|:---|:---:|:---|
| Filme — Gênero | N:N | Um filme pode possuir vários gêneros, e um gênero pode estar associado a vários filmes. |
| Filme — Categoria | N:N | Um filme pode possuir várias categorias, e uma categoria pode estar associada a vários filmes. |
| Filme — Ator | N:N | Um filme pode possuir vários atores, e um ator pode participar de vários filmes. |
| Sócio — Locação | 1:N | Um sócio pode realizar várias locações, mas cada locação pertence a um único sócio. |
| Funcionário — Locação | 1:N | Um funcionário pode registrar várias locações, mas cada locação é registrada por um único funcionário. |
| Locação — ItemLocacao | 1:N | Uma locação possui um ou mais itens. |
| ItemLocacao — Filme | N:1 | Cada item representa um filme, e um filme pode aparecer em vários itens de locações diferentes. |

---

# 3. Diagrama de Classes — Acervo

Este diagrama detalha as classes responsáveis pelo gerenciamento do acervo da videolocadora.

```mermaid
classDiagram
    direction TB

    class Filme {
        -int id
        -String titulo
        -int anoLancamento
        -int quantidadeTotal
        -int quantidadeDisponivel
        +possuiDisponibilidade() bool
        +baixarDisponibilidade(int quantidade) void
        +reporDisponibilidade(int quantidade) void
    }

    class Genero {
        -int id
        -String nome
        -String descricao
    }

    class Categoria {
        -int id
        -String nome
        -String descricao
    }

    class Ator {
        -int id
        -String nome
        -Date dataNascimento
    }

    Filme "*" -- "*" Genero : possui
    Filme "*" -- "*" Categoria : classificado em
    Filme "*" -- "*" Ator : possui elenco
```

### 3.1. Descrição das classes

**Filme**

Representa um título disponível no acervo da videolocadora.

- `id`: identificador único do filme.
- `titulo`: nome do filme.
- `anoLancamento`: ano de lançamento.
- `quantidadeTotal`: quantidade total de cópias pertencentes à locadora.
- `quantidadeDisponivel`: quantidade de cópias disponíveis para locação.

Métodos:
- `possuiDisponibilidade()`: verifica se existe alguma cópia disponível.
- `baixarDisponibilidade()`: diminui a quantidade disponível.
- `reporDisponibilidade()`: aumenta a quantidade disponível.

**Genero**

Armazena os gêneros cinematográficos utilizados na classificação dos filmes.

**Categoria**

Armazena as categorias utilizadas para organizar os filmes.

**Ator**

Armazena os dados dos atores que participam dos filmes.

---

# 4. Diagrama de Classes — Locações

Este diagrama detalha o processo de locação, identificando os participantes e os registros necessários para armazenar uma operação.

```mermaid
classDiagram
    direction TB

    class Socio {
        -int id
        -String nome
        -String cpf
        -String telefone
        -String email
        -String endereco
        -bool ativo
        +podeRealizarLocacao() bool
    }

    class Funcionario {
        -int id
        -String nome
        -String cpf
        -String telefone
        -String email
    }

    class Locacao {
        -int id
        -Date dataLocacao
        -Date dataPrevistaDevolucao
        -String status
        +adicionarItem(ItemLocacao item) void
        +removerItem(ItemLocacao item) void
        +finalizar() void
        +cancelar() void
    }

    class ItemLocacao {
        -int id
        -int quantidade
    }

    class Filme {
        -int id
        -String titulo
        -int quantidadeTotal
        -int quantidadeDisponivel
        +possuiDisponibilidade() bool
        +baixarDisponibilidade(int quantidade) void
        +reporDisponibilidade(int quantidade) void
    }

    Socio "1" -- "0..*" Locacao : realiza
    Funcionario "1" -- "0..*" Locacao : registra

    Locacao "1" *-- "1..*" ItemLocacao : contém
    ItemLocacao "*" --> "1" Filme : referencia
```

### 4.1. Descrição das classes

**Socio**

Representa o cliente que utiliza os serviços da videolocadora.

O atributo `ativo` indica se o sócio está habilitado para realizar novas locações.

**Funcionario**

Representa o funcionário responsável por registrar as operações no sistema.

**Locacao**

Representa uma operação de locação.

Seus atributos permitem identificar quando a locação foi realizada, quando está prevista a devolução e qual é sua situação atual.

**ItemLocacao**

Representa cada filme incluído em uma locação.

Essa classe é necessária porque uma locação pode conter vários filmes. Além disso, permite armazenar a quantidade de cópias de cada filme incluídas na operação.

**Filme**

É referenciado por cada item de locação, permitindo identificar quais filmes foram locados.

---

# 5. Diagrama de Classes — Relatórios

A emissão do relatório de filmes mais locados pode ser implementada por meio de uma classe responsável por consultar e organizar os dados das locações.

Essa classe representa um serviço de aplicação, não uma entidade que necessariamente precisa ser armazenada no banco de dados.

```mermaid
classDiagram
    direction TB

    class RelatorioFilmesMaisLocados {
        +gerarRelatorio() List
        +calcularQuantidadeLocacoes(Filme filme) int
        +ordenarPorQuantidade(List filmes) List
    }

    class Locacao {
        -int id
        -Date dataLocacao
        -String status
    }

    class ItemLocacao {
        -int id
        -int quantidade
    }

    class Filme {
        -int id
        -String titulo
        -int quantidadeTotal
        -int quantidadeDisponivel
    }

    RelatorioFilmesMaisLocados ..> Locacao : consulta
    Locacao "1" *-- "1..*" ItemLocacao : contém
    ItemLocacao "*" --> "1" Filme : referencia
```

### 5.1. Funcionamento

1. O funcionário solicita a emissão do relatório.
2. O serviço consulta as locações registradas.
3. Os itens das locações são agrupados por filme.
4. O serviço contabiliza a quantidade de locações de cada filme.
5. Os filmes são ordenados pela quantidade de locações.
6. O resultado é apresentado ao funcionário.

---

# 6. Considerações sobre a modelagem

### 6.1. Por que existe a classe ItemLocacao?

Uma locação pode conter vários filmes. Se relacionássemos diretamente `Locacao` e `Filme`, perderíamos a possibilidade de armazenar informações específicas de cada filme dentro daquela operação.

Por isso, utilizamos uma classe intermediária:

```text
Locacao
   |
   | 1
   |
   | *
ItemLocacao
   |
   | *
   |
   | 1
Filme
```

Assim, cada item pertence a uma locação e referencia um filme.

### 6.2. Por que utilizar relacionamentos N:N?

Um filme pode possuir vários atores, gêneros e categorias.

Da mesma maneira, um ator pode participar de vários filmes, um gênero pode classificar vários filmes e uma categoria pode organizar vários filmes.

Em um banco de dados relacional, esses relacionamentos normalmente exigem tabelas intermediárias:

- `filme_genero`
- `filme_categoria`
- `filme_ator`

### 6.3. Regras de consistência

Algumas regras importantes devem ser respeitadas durante a implementação:

- A quantidade disponível de um filme nunca pode ser negativa.
- A quantidade disponível nunca pode ser superior à quantidade total.
- Uma locação deve possuir pelo menos um item.
- Uma locação deve estar associada a um único sócio.
- Uma locação deve ser registrada por um funcionário.
- O cancelamento de uma locação já confirmada deve tratar a devolução das quantidades ao estoque.

### 6.4. Decisões que ainda podem ser ampliadas

A modelagem atual representa as funcionalidades definidas nos casos de uso. Algumas funcionalidades podem exigir novas classes futuramente:

| Funcionalidade | Possível classe |
|:---|:---|
| Controle individual de cada cópia física | Exemplar |
| Controle de devoluções | Devolucao |
| Controle de multas | Multa |
| Controle de pagamentos | Pagamento |
| Controle de usuários e permissões | Usuario |
| Histórico de alterações | Auditoria |

Essas classes não foram incluídas no modelo principal porque ainda não fazem parte dos requisitos definidos para o exercício.

---

# 7. Conclusão

Os diagramas apresentados representam a estrutura inicial do sistema de videolocadora.

O diagrama geral apresenta a visão completa das entidades e seus relacionamentos, enquanto os diagramas específicos detalham o acervo, as locações e a geração de relatórios.

Essa modelagem pode servir como base para a implementação das classes em uma linguagem orientada a objetos e para a elaboração posterior do modelo de banco de dados.

# Diagramas de Objetos — Sistema de Videolocadora

Os diagramas de objetos apresentam exemplos de instâncias das classes definidas no diagrama de classes. Cada objeto possui valores concretos para seus atributos e mantém ligações com outros objetos conforme os relacionamentos estabelecidos no sistema.

Os exemplos a seguir representam situações hipotéticas de execução do sistema.

---

## DO-01 — Objetos do Acervo

Este diagrama apresenta instâncias de filmes, gêneros, categorias e atores cadastrados no sistema.

```mermaid
classDiagram
    class filme1 {
        id = 1
        titulo = "Interestelar"
        anoLancamento = 2014
        quantidadeTotal = 5
        quantidadeDisponivel = 3
    }

    class genero1 {
        id = 1
        nome = "Ficção Científica"
    }

    class genero2 {
        id = 2
        nome = "Drama"
    }

    class categoria1 {
        id = 1
        nome = "Aventura"
    }

    class ator1 {
        id = 1
        nome = "Matthew McConaughey"
    }

    class ator2 {
        id = 2
        nome = "Anne Hathaway"
    }

    filme1 -- genero1
    filme1 -- genero2
    filme1 -- categoria1
    filme1 -- ator1
    filme1 -- ator2
```

**Interpretação:**

- O filme `filme1` representa o título *Interestelar*.
- O filme está associado a dois gêneros.
- O filme está associado a uma categoria.
- O elenco cadastrado inclui dois atores.
- Existem cinco unidades cadastradas, das quais três estão disponíveis.

---

## DO-02 — Objetos de uma Locação

Este diagrama representa uma locação realizada por um sócio e registrada por um funcionário.

```mermaid
classDiagram
    class socio1 {
        id = 10
        nome = "Carlos Silva"
        cpf = "12345678900"
        telefone = "62999999999"
        ativo = true
    }

    class funcionario1 {
        id = 3
        nome = "Ana Souza"
        cpf = "98765432100"
    }

    class locacao1 {
        id = 100
        dataLocacao = "2026-12-10"
        dataPrevistaDevolucao = "2026-12-15"
        status = "Em andamento"
    }

    class item1 {
        id = 1
        quantidade = 1
    }

    class item2 {
        id = 2
        quantidade = 1
    }

    class filme1 {
        id = 1
        titulo = "Interestelar"
    }

    class filme2 {
        id = 2
        titulo = "Matrix"
    }

    socio1 -- locacao1
    funcionario1 -- locacao1
    locacao1 *-- item1
    locacao1 *-- item2
    item1 --> filme1
    item2 --> filme2
```

**Interpretação:**

- O sócio Carlos Silva realizou a locação `locacao1`.
- A funcionária Ana Souza registrou a operação.
- A locação possui dois itens.
- O primeiro item corresponde ao filme *Interestelar*.
- O segundo item corresponde ao filme *Matrix*.

A composição indica que os itens pertencem à locação e não existem independentemente dela.

---

## DO-03 — Objetos de Múltiplas Locações

Este diagrama demonstra como um mesmo filme pode aparecer em diferentes locações e como esses registros podem ser utilizados para gerar o relatório de filmes mais locados.

```mermaid
classDiagram
    class socio1 {
        id = 10
        nome = "Carlos Silva"
    }

    class socio2 {
        id = 11
        nome = "Mariana Costa"
    }

    class funcionario1 {
        id = 3
        nome = "Ana Souza"
    }

    class locacao1 {
        id = 100
        dataLocacao = "2026-12-01"
        status = "Finalizada"
    }

    class locacao2 {
        id = 101
        dataLocacao = "2026-12-03"
        status = "Finalizada"
    }

    class locacao3 {
        id = 102
        dataLocacao = "2026-12-05"
        status = "Em andamento"
    }

    class item1 {
        id = 1
        quantidade = 1
    }

    class item2 {
        id = 2
        quantidade = 1
    }

    class item3 {
        id = 3
        quantidade = 1
    }

    class filme1 {
        id = 1
        titulo = "Interestelar"
    }

    class filme2 {
        id = 2
        titulo = "Matrix"
    }

    socio1 -- locacao1
    socio2 -- locacao2
    socio1 -- locacao3

    funcionario1 -- locacao1
    funcionario1 -- locacao2
    funcionario1 -- locacao3

    locacao1 *-- item1
    locacao2 *-- item2
    locacao3 *-- item3

    item1 --> filme1
    item2 --> filme1
    item3 --> filme2
```

**Interpretação:**

- *Interestelar* aparece em duas locações.
- *Matrix* aparece em uma locação.
- O relatório pode utilizar os itens das locações para calcular a quantidade de vezes que cada filme foi locado.
- O status das locações pode ser considerado na regra de cálculo do relatório.

**Observação:** é necessário definir a regra de negócio para determinar quais locações entram no relatório. Por exemplo, contar apenas locações confirmadas ou finalizadas, excluindo as canceladas.

---

## Considerações finais

Os diagramas apresentados demonstram diferentes estados possíveis do sistema:

1. **DO-01 — Acervo:** exemplifica o cadastro e os relacionamentos de um filme.
2. **DO-02 — Locação:** exemplifica uma operação envolvendo sócio, funcionário, locação, itens e filmes.
3. **DO-03 — Relatório:** exemplifica como diferentes locações podem compartilhar referências aos mesmos filmes.

Os diagramas de objetos não substituem os diagramas de classes. Eles complementam a modelagem, demonstrando exemplos concretos de como as classes podem ser instanciadas e relacionadas durante a execução do sistema.

# Diagrama de Pacotes — Sistema de Videolocadora

## 1. Objetivo

O diagrama de pacotes apresenta a organização lógica do sistema, agrupando classes que possuem responsabilidades relacionadas.

Essa divisão facilita a compreensão da arquitetura, reduz o acoplamento entre módulos e ajuda a organizar a implementação do sistema.

## 2. Organização dos pacotes

O sistema será dividido nos seguintes pacotes:

| Pacote | Responsabilidade | Principais classes |
|---|---|---|
| `Acervo` | Gerenciar filmes e seus dados de classificação e elenco. | Filme, Gênero, Categoria, Ator |
| `Usuarios` | Gerenciar os usuários do sistema. | Sócio, Funcionário |
| `Locacoes` | Controlar as locações e seus respectivos itens. | Locação, ItemLocação |
| `Relatorios` | Gerar informações e estatísticas sobre as locações. | RelatórioFilmesMaisLocados |
| `Aplicacao` | Coordenar a execução dos casos de uso. | Serviços de aplicação e controladores |

## 3. Diagrama geral de pacotes

```mermaid
flowchart TB
    subgraph Aplicacao["Aplicacao"]
        UC["Casos de uso"]
    end

    subgraph Usuarios["Usuarios"]
        Socio["Socio"]
        Funcionario["Funcionario"]
    end

    subgraph Acervo["Acervo"]
        Filme["Filme"]
        Genero["Genero"]
        Categoria["Categoria"]
        Ator["Ator"]
    end

    subgraph Locacoes["Locacoes"]
        Locacao["Locacao"]
        Item["ItemLocacao"]
    end

    subgraph Relatorios["Relatorios"]
        Relatorio["RelatorioFilmesMaisLocados"]
    end

    UC --> Usuarios
    UC --> Acervo
    UC --> Locacoes
    UC --> Relatorios

    Locacoes --> Usuarios
    Locacoes --> Acervo

    Relatorios --> Locacoes
    Relatorios --> Acervo
```

**Interpretação:**

- `Aplicacao` coordena os casos de uso e utiliza os demais pacotes.
- `Usuarios` mantém as informações de sócios e funcionários.
- `Acervo` concentra os dados dos filmes e suas classificações.
- `Locacoes` utiliza informações dos usuários e do acervo para registrar as locações.
- `Relatorios` consulta as informações das locações e dos filmes para produzir os relatórios.

As setas representam dependências entre pacotes, não necessariamente associações diretas entre todas as classes pertencentes a eles.

## 4. Diagrama detalhado dos pacotes

O diagrama seguinte apresenta uma organização interna mais próxima da implementação, incluindo as classes pertencentes a cada pacote.

```mermaid
classDiagram
    namespace Acervo {
        class Filme {
            -int id
            -String titulo
            -int anoLancamento
            -int quantidadeTotal
            -int quantidadeDisponivel
            +possuiDisponibilidade()
        }

        class Genero {
            -int id
            -String nome
            -String descricao
        }

        class Categoria {
            -int id
            -String nome
            -String descricao
        }

        class Ator {
            -int id
            -String nome
            -Date dataNascimento
        }
    }

    namespace Usuarios {
        class Socio {
            -int id
            -String nome
            -String cpf
            -String telefone
            -String email
            -String endereco
            -boolean ativo
            +podeRealizarLocacao()
        }

        class Funcionario {
            -int id
            -String nome
            -String cpf
            -String telefone
            -String email
        }
    }

    namespace Locacoes {
        class Locacao {
            -int id
            -Date dataLocacao
            -Date dataPrevistaDevolucao
            -String status
            +adicionarItem()
            +removerItem()
            +finalizar()
            +cancelar()
        }

        class ItemLocacao {
            -int id
            -int quantidade
        }
    }

    namespace Relatorios {
        class RelatorioFilmesMaisLocados {
            +gerarRelatorio()
            +calcularQuantidadeLocacoes()
            +ordenarPorQuantidade()
        }
    }
```

## 5. Justificativa da divisão

### Acervo

Responsável pela manutenção dos filmes disponíveis na videolocadora. As classes `Genero`, `Categoria` e `Ator` complementam as informações dos filmes.

### Usuarios

Agrupa as classes que representam as pessoas que interagem com o sistema. O pacote diferencia os sócios, que realizam locações, dos funcionários, que operam o sistema.

### Locacoes

Responsável pelo registro e gerenciamento das locações. A classe `Locacao` representa a operação, enquanto `ItemLocacao` representa cada filme incluído nela.

### Relatorios

Concentra a lógica necessária para gerar relatórios administrativos, como o levantamento dos filmes mais locados.

### Aplicacao

Responsável por coordenar os casos de uso e intermediar as operações entre os demais pacotes. Não representa necessariamente uma classe específica, mas uma camada de organização da aplicação.

## 6. Considerações finais

A divisão em pacotes permite separar responsabilidades e organizar o sistema em módulos com propósitos bem definidos.

Essa organização também facilita futuras expansões, como a inclusão de novos relatórios, funcionalidades de devolução de filmes e controle individual de exemplares, sem exigir que toda a estrutura do sistema seja modificada.

# Diagramas de Sequência — Sistema de Videolocadora

## 1. Objetivo

Os diagramas de sequência representam a interação entre os atores e os componentes do sistema durante a execução dos casos de uso.

Cada diagrama apresenta:
- **Ator:** pessoa que inicia ou participa da operação.
- **Interface:** elemento pelo qual o ator interage com o sistema.
- **Controlador:** coordena a execução do caso de uso.
- **Entidades:** objetos que representam os dados e as regras de negócio.
- **Repositório:** componente responsável por consultar e persistir informações.

Os controladores e repositórios utilizados nos diagramas são papéis de implementação propostos para representar as interações. Não precisam necessariamente ser classes do modelo conceitual original.

---

## 2. DS-01 — Cadastrar Filme

**Caso de uso relacionado:** UC-01 — Gerenciar Filmes.

**Ator principal:** Funcionário.

**Objetivo:** Permitir que o funcionário cadastre um novo filme, informando seus dados e relacionamentos com gêneros, categorias e atores.

```mermaid
sequenceDiagram
    actor Funcionario
    participant Interface
    participant Controlador
    participant FilmeRepo as Repositorio de Filmes
    participant Acervo

    Funcionario->>Interface: Solicitar cadastro de filme
    Interface-->>Funcionario: Exibir formulario

    Funcionario->>Interface: Informar dados do filme
    Interface->>Controlador: cadastrarFilme(dados)

    Controlador->>Controlador: Validar dados informados

    alt Dados invalidos
        Controlador-->>Interface: Informar erros de validacao
        Interface-->>Funcionario: Exibir mensagens de erro
    else Dados validos
        Controlador->>FilmeRepo: buscarPorTitulo(titulo)
        FilmeRepo->>Acervo: Consultar filme
        Acervo-->>FilmeRepo: Resultado da consulta
        FilmeRepo-->>Controlador: Resultado da busca

        alt Filme ja cadastrado
            Controlador-->>Interface: Informar duplicidade
            Interface-->>Funcionario: Exibir mensagem
        else Filme nao cadastrado
            Controlador->>Acervo: Verificar generos, categorias e atores
            Acervo-->>Controlador: Confirmar relacionamentos

            Controlador->>FilmeRepo: salvar(filme)
            FilmeRepo-->>Controlador: Confirmar cadastro

            Controlador-->>Interface: Cadastro realizado
            Interface-->>Funcionario: Exibir confirmacao
        end
    end
```

**Interpretação:**

1. O funcionário solicita o cadastro de um filme.
2. O sistema apresenta um formulário.
3. O funcionário informa os dados necessários.
4. O controlador valida as informações.
5. O sistema verifica se já existe um filme cadastrado com o mesmo título, conforme a regra de identificação adotada.
6. Caso não exista, verifica os relacionamentos informados.
7. O filme é persistido e o funcionário recebe a confirmação.

**Fluxos alternativos:**
- Dados inválidos: o sistema informa os campos que precisam ser corrigidos.
- Filme duplicado: o cadastro não é realizado.

---

## 3. DS-02 — Cadastrar Gênero

**Caso de uso relacionado:** UC-02 — Gerenciar Gêneros.

**Ator principal:** Funcionário.

**Objetivo:** Permitir o cadastro de um novo gênero cinematográfico.

```mermaid
sequenceDiagram
    actor Funcionario
    participant Interface
    participant Controlador
    participant GeneroRepo as Repositorio de Generos
    participant Genero

    Funcionario->>Interface: Solicitar cadastro de genero
    Interface-->>Funcionario: Exibir formulario

    Funcionario->>Interface: Informar nome e descricao
    Interface->>Controlador: cadastrarGenero(dados)

    Controlador->>Controlador: Validar dados

    alt Dados invalidos
        Controlador-->>Interface: Informar erros
        Interface-->>Funcionario: Exibir mensagens
    else Dados validos
        Controlador->>GeneroRepo: buscarPorNome(nome)
        GeneroRepo->>Genero: Consultar genero
        Genero-->>GeneroRepo: Resultado
        GeneroRepo-->>Controlador: Resultado da busca

        alt Genero ja cadastrado
            Controlador-->>Interface: Informar duplicidade
            Interface-->>Funcionario: Exibir mensagem
        else Genero nao cadastrado
            Controlador->>Genero: criar(dados)
            Genero-->>Controlador: Genero criado
            Controlador->>GeneroRepo: salvar(genero)
            GeneroRepo-->>Controlador: Confirmar cadastro

            Controlador-->>Interface: Cadastro realizado
            Interface-->>Funcionario: Exibir confirmacao
        end
    end
```

**Interpretação:**

1. O funcionário solicita o cadastro de um gênero.
2. O sistema apresenta o formulário.
3. O funcionário informa o nome e a descrição.
4. O controlador valida os dados.
5. O sistema verifica se já existe um gênero com o mesmo nome.
6. Se não houver duplicidade, o gênero é criado e armazenado.
7. O sistema confirma a operação.

**Fluxos alternativos:**
- Dados inválidos: o sistema informa os erros.
- Gênero duplicado: o sistema impede o cadastro.

---

## 4. DS-03 — Cadastrar Sócio

**Caso de uso relacionado:** UC-06 — Gerenciar Sócios.

**Ator principal:** Funcionário.

**Objetivo:** Permitir que o funcionário cadastre um novo sócio na videolocadora.

```mermaid
sequenceDiagram
    actor Funcionario
    participant Interface
    participant Controlador
    participant SocioRepo as Repositorio de Socios
    participant Socio

    Funcionario->>Interface: Solicitar cadastro de socio
    Interface-->>Funcionario: Exibir formulario

    Funcionario->>Interface: Informar dados pessoais
    Interface->>Controlador: cadastrarSocio(dados)

    Controlador->>Controlador: Validar dados

    alt Dados invalidos
        Controlador-->>Interface: Informar erros
        Interface-->>Funcionario: Exibir mensagens
    else Dados validos
        Controlador->>SocioRepo: buscarPorCPF(cpf)
        SocioRepo->>Socio: Consultar socio
        Socio-->>SocioRepo: Resultado
        SocioRepo-->>Controlador: Resultado da busca

        alt CPF ja cadastrado
            Controlador-->>Interface: Informar socio existente
            Interface-->>Funcionario: Exibir mensagem
        else CPF nao cadastrado
            Controlador->>Socio: criar(dados)
            Socio-->>Controlador: Socio criado
            Controlador->>SocioRepo: salvar(socio)
            SocioRepo-->>Controlador: Confirmar cadastro

            Controlador-->>Interface: Cadastro realizado
            Interface-->>Funcionario: Exibir confirmacao
        end
    end
```

**Interpretação:**

1. O funcionário solicita o cadastro de um sócio.
2. O sistema apresenta o formulário.
3. O funcionário informa os dados pessoais.
4. O controlador verifica a validade das informações.
5. O sistema consulta o CPF para verificar se o sócio já está cadastrado.
6. Se não houver duplicidade, o novo sócio é criado e armazenado.
7. O sistema confirma o cadastro.

**Fluxos alternativos:**
- Dados inválidos: o sistema solicita a correção.
- CPF já cadastrado: o sistema impede a duplicação.

---

## 5. DS-04 — Realizar Locação

**Caso de uso relacionado:** UC-07 — Realizar Locação.

**Ator principal:** Funcionário.

**Ator secundário:** Sócio.

**Objetivo:** Permitir que o funcionário registre a locação de um ou mais filmes para um sócio.

```mermaid
sequenceDiagram
    actor Funcionario
    actor Socio
    participant Interface
    participant Controlador
    participant SocioRepo as Repositorio de Socios
    participant FilmeRepo as Repositorio de Filmes
    participant LocacaoRepo as Repositorio de Locacoes
    participant Locacao
    participant Filme

    Funcionario->>Interface: Iniciar locacao
    Interface-->>Funcionario: Solicitar identificacao do socio

    Funcionario->>Interface: Informar CPF do socio
    Interface->>Controlador: consultarSocio(cpf)

    Controlador->>SocioRepo: buscarPorCPF(cpf)
    SocioRepo-->>Controlador: Dados do socio

    alt Socio nao encontrado ou inativo
        Controlador-->>Interface: Informar socio indisponivel
        Interface-->>Funcionario: Exibir mensagem
    else Socio encontrado e ativo
        Controlador->>SocioRepo: verificarRestricoes(socio)
        SocioRepo-->>Controlador: Resultado da verificacao

        alt Socio possui restricoes
            Controlador-->>Interface: Informar restricao
            Interface-->>Funcionario: Exibir motivo
        else Socio sem restricoes
            Interface-->>Funcionario: Permitir selecao de filmes

            loop Para cada filme selecionado
                Funcionario->>Interface: Informar filme
                Interface->>Controlador: adicionarFilme(idFilme)

                Controlador->>FilmeRepo: buscarPorId(idFilme)
                FilmeRepo-->>Controlador: Dados do filme

                alt Filme indisponivel ou inexistente
                    Controlador-->>Interface: Informar indisponibilidade
                    Interface-->>Funcionario: Exibir mensagem
                else Filme disponivel
                    Controlador->>Locacao: adicionarItem(filme)
                    Locacao-->>Controlador: Item adicionado
                    Controlador-->>Interface: Atualizar lista de filmes
                end
            end

            Funcionario->>Interface: Confirmar locacao
            Interface->>Controlador: confirmarLocacao()

            Controlador->>Controlador: Verificar itens da locacao

            alt Nenhum filme selecionado
                Controlador-->>Interface: Solicitar selecao de filmes
                Interface-->>Funcionario: Exibir mensagem
            else Locacao valida
                Controlador->>Locacao: finalizar()
                Locacao-->>Controlador: Locacao confirmada

                loop Para cada item da locacao
                    Controlador->>Filme: baixarDisponibilidade(1)
                    Filme-->>Controlador: Disponibilidade atualizada
                end

                Controlador->>LocacaoRepo: salvar(locacao)
                LocacaoRepo-->>Controlador: Confirmar registro

                Controlador-->>Interface: Locacao realizada
                Interface-->>Funcionario: Exibir comprovante
                Interface-->>Socio: Exibir dados da locacao
            end
        end
    end
```

**Interpretação:**

1. O funcionário inicia uma locação.
2. O sistema solicita a identificação do sócio.
3. O funcionário informa o CPF.
4. O sistema consulta o cadastro e verifica se o sócio está ativo e sem restrições.
5. O funcionário seleciona os filmes desejados.
6. O sistema verifica a disponibilidade de cada filme.
7. Os filmes disponíveis são adicionados à locação.
8. O funcionário confirma a operação.
9. O sistema valida a locação, atualiza as quantidades disponíveis e registra a operação.
10. O sistema apresenta a confirmação ao funcionário e os dados da locação ao sócio.

**Fluxos alternativos:**
- Sócio inexistente ou inativo: a operação não prossegue.
- Sócio com restrições: o sistema informa o motivo.
- Filme indisponível: o sistema informa que o filme não pode ser locado.
- Nenhum filme selecionado: o sistema solicita a seleção de pelo menos um filme.

**Observação de implementação:** a confirmação, a atualização da disponibilidade e o registro da locação devem ocorrer em uma única transação de banco de dados. Assim, se alguma etapa falhar, as alterações podem ser revertidas para evitar inconsistências.

---

## 6. DS-05 — Emitir Relatório de Filmes Mais Locados

**Caso de uso relacionado:** UC-05 — Emitir Relatório de Filmes Mais Locados.

**Ator principal:** Funcionário.

**Objetivo:** Permitir que o funcionário consulte um relatório com os filmes que possuem maior quantidade de locações.

```mermaid
sequenceDiagram
    actor Funcionario
    participant Interface
    participant Controlador
    participant Relatorio as Servico de Relatorios
    participant LocacaoRepo as Repositorio de Locacoes
    participant FilmeRepo as Repositorio de Filmes

    Funcionario->>Interface: Solicitar relatorio
    Interface-->>Funcionario: Solicitar parametros

    Funcionario->>Interface: Informar periodo
    Interface->>Controlador: gerarRelatorio(periodo)

    Controlador->>Relatorio: gerarRelatorio(periodo)
    Relatorio->>LocacaoRepo: consultarItensLocados(periodo)
    LocacaoRepo-->>Relatorio: Itens das locacoes

    Relatorio->>Relatorio: Calcular quantidade de locacoes por filme

    Relatorio->>FilmeRepo: consultarDadosDosFilmes()
    FilmeRepo-->>Relatorio: Dados dos filmes

    Relatorio->>Relatorio: Associar dados e ordenar resultados

    alt Nenhuma locacao encontrada
        Relatorio-->>Controlador: Relatorio sem resultados
        Controlador-->>Interface: Informar ausencia de dados
        Interface-->>Funcionario: Exibir mensagem
    else Existem locacoes
        Relatorio-->>Controlador: Dados do relatorio
        Controlador-->>Interface: Apresentar resultados
        Interface-->>Funcionario: Exibir relatorio

        opt Funcionario solicita exportacao
            Funcionario->>Interface: Exportar relatorio
            Interface->>Controlador: exportarRelatorio()
            Controlador->>Relatorio: Gerar arquivo
            Relatorio-->>Controlador: Arquivo gerado
            Controlador-->>Interface: Disponibilizar arquivo
            Interface-->>Funcionario: Entregar arquivo
        end
    end
```

**Interpretação:**

1. O funcionário solicita a emissão do relatório.
2. O sistema solicita os parâmetros de consulta, como o período.
3. O controlador solicita ao serviço de relatórios a geração dos dados.
4. O serviço consulta as locações registradas.
5. O serviço calcula a quantidade de locações por filme.
6. Os dados dos filmes são recuperados para compor o relatório.
7. Os resultados são organizados em ordem decrescente de quantidade de locações.
8. O sistema apresenta o relatório ao funcionário.
9. Caso solicitado, o sistema também disponibiliza a exportação.

**Fluxos alternativos:**
- Nenhuma locação encontrada: o sistema informa que não existem dados para o período.
- Exportação solicitada: o sistema gera o arquivo e o disponibiliza ao funcionário.

**Regra de negócio a definir:** o relatório deve contar locações finalizadas, todas as locações confirmadas ou outro conjunto de situações? Essa definição precisa ser consistente para evitar contabilizar locações canceladas indevidamente.

---

## 7. Considerações finais

Os diagramas de sequência representam os principais processos do sistema e demonstram como os componentes colaboram para executar as funcionalidades.

| Diagrama | Caso de uso | Processo representado |
|---|---|---|
| DS-01 | UC-01 | Cadastro de filme |
| DS-02 | UC-02 | Cadastro de gênero |
| DS-03 | UC-06 | Cadastro de sócio |
| DS-04 | UC-07 | Realização de locação |
| DS-05 | UC-05 | Emissão de relatório |

Os diagramas podem ser utilizados como referência para a implementação dos casos de uso, pois evidenciam a ordem das operações, as validações necessárias e as respostas do sistema em situações alternativas.

**Nota:** os nomes `Interface`, `Controlador`, `Repositorio` e `Servico de Relatorios` representam responsabilidades arquiteturais. Eles podem ser transformados em classes concretas durante a implementação, mas não precisam ser confundidos com as entidades do domínio apresentadas no diagrama de classes.

# Diagramas de Comunicação — Sistema de Videolocadora

## 1. Objetivo

Os diagramas de comunicação representam como diferentes objetos colaboram para executar uma funcionalidade do sistema.

Cada objeto possui uma responsabilidade específica e troca mensagens com outros objetos para concluir determinada operação.

Os números nas mensagens indicam a ordem em que as interações acontecem. Quando existem mensagens subordinadas, pode-se utilizar uma numeração hierárquica, como `2.1` e `2.2`.

---

## 2. DC-01 — Gerenciar Filmes

Este diagrama representa a interação entre o funcionário, a interface do sistema, o controlador de filmes e os objetos responsáveis pelo cadastro.

### Objetos envolvidos

| Objeto | Responsabilidade |
|---|---|
| `funcionario:Funcionario` | Solicita o cadastro do filme. |
| `telaFilmes: TelaFilmes` | Recebe os dados informados. |
| `controleFilmes: ControleFilmes` | Coordena a operação de cadastro. |
| `filme:Filme` | Representa o filme cadastrado. |
| `repositorioFilmes: RepositorioFilmes` | Consulta e persiste os filmes. |

### Diagrama

```mermaid
flowchart TB
    F["funcionario:Funcionario"]
    T["telaFilmes:TelaFilmes"]
    C["controleFilmes:ControleFilmes"]
    R["repositorioFilmes:RepositorioFilmes"]
    M["filme:Filme"]

    F -->|"1: solicitarCadastro()"| T
    T -->|"2: enviarDados(dados)"| C
    C -->|"3: verificarExistencia(dados)"| R
    R -->|"4: resultadoConsulta()"| C
    C -->|"5: criarFilme(dados)"| M
    C -->|"6: salvar(filme)"| R
    R -->|"7: confirmarCadastro()"| C
    C -->|"8: exibirConfirmacao()"| T
    T -->|"9: informarResultado()"| F
```

### Descrição das mensagens

1. O funcionário solicita o cadastro de um novo filme.
2. A interface encaminha os dados preenchidos ao controlador.
3. O controlador consulta o repositório para verificar se o filme já existe.
4. O repositório retorna o resultado da consulta.
5. Caso não exista duplicidade e os dados sejam válidos, o controlador cria o objeto `Filme`.
6. O controlador solicita ao repositório que persista o novo filme.
7. O repositório confirma a operação.
8. O controlador solicita à interface que apresente a confirmação.
9. A interface informa o resultado ao funcionário.

**Fluxo alternativo:** se o filme já estiver cadastrado ou os dados forem inválidos, o controlador interrompe a operação e solicita à interface que apresente a mensagem correspondente.

---

## 3. DC-02 — Realizar Locação

Este diagrama representa a comunicação entre os objetos envolvidos na realização de uma locação.

### Objetos envolvidos

| Objeto | Responsabilidade |
|---|---|
| `funcionario:Funcionario` | Opera o sistema e inicia a locação. |
| `telaLocacao:TelaLocacao` | Recebe os dados da locação. |
| `controleLocacao:ControleLocacao` | Coordena o processo. |
| `repositorioSocios:RepositorioSocios` | Consulta os dados do sócio. |
| `repositorioFilmes:RepositorioFilmes` | Consulta os filmes e sua disponibilidade. |
| `locacao:Locacao` | Representa a locação. |
| `item:ItemLocacao` | Representa um filme incluído na locação. |
| `repositorioLocacoes:RepositorioLocacoes` | Persiste a locação e seus itens. |

### Diagrama

```mermaid
flowchart TB
    F["funcionario:Funcionario"]
    T["telaLocacao:TelaLocacao"]
    C["controleLocacao:ControleLocacao"]
    RS["repositorioSocios:RepositorioSocios"]
    RF["repositorioFilmes:RepositorioFilmes"]
    L["locacao:Locacao"]
    I["item:ItemLocacao"]
    RL["repositorioLocacoes:RepositorioLocacoes"]

    F -->|"1: iniciarLocacao()"| T
    T -->|"2: informarSocio(id)"| C
    C -->|"3: buscarSocio(id)"| RS
    RS -->|"4: retornarSocio()"| C
    C -->|"5: verificarElegibilidade(socio)"| C
    C -->|"6: solicitarFilmes()"| T
    T -->|"7: informarFilme(id)"| C
    C -->|"8: consultarDisponibilidade(id)"| RF
    RF -->|"9: retornarDisponibilidade()"| C
    C -->|"10: criarLocacao(socio)"| L
    C -->|"11: adicionarItem(filme)"| L
    L -->|"11.1: criarItem(filme)"| I
    F -->|"12: confirmarLocacao()"| T
    T -->|"13: confirmar()"| C
    C -->|"14: salvar(locacao)"| RL
    RL -->|"15: confirmarRegistro()"| C
    C -->|"16: atualizarDisponibilidade()"| RF
    C -->|"17: exibirConfirmacao()"| T
    T -->|"18: informarResultado()"| F
```

### Descrição das mensagens

1. O funcionário inicia uma nova locação.
2. A interface encaminha a identificação do sócio ao controlador.
3. O controlador solicita a consulta do sócio.
4. O repositório retorna os dados encontrados.
5. O controlador verifica se o sócio está apto a realizar a locação.
6. A interface é instruída a solicitar os filmes desejados.
7. O funcionário informa um filme.
8. O controlador consulta sua disponibilidade.
9. O repositório retorna o resultado da consulta.
10. Após a seleção dos filmes, o controlador cria uma locação.
11. O controlador solicita a inclusão de um filme na locação.
11.1. A locação cria um item correspondente ao filme selecionado.
12. O funcionário confirma a operação.
13. A interface encaminha a confirmação ao controlador.
14. O controlador solicita o registro da locação.
15. O repositório confirma o registro.
16. O controlador solicita a atualização da disponibilidade dos filmes.
17. O controlador solicita à interface que apresente a confirmação.
18. A interface informa o resultado ao funcionário.

**Fluxos alternativos:**

- Se o sócio não estiver cadastrado, o processo é interrompido.
- Se o sócio possuir alguma restrição, a locação não poderá ser confirmada.
- Se um filme estiver indisponível, ele não poderá ser incluído.
- Se o funcionário cancelar a operação antes da confirmação, a locação não será registrada.

---

## 4. DC-03 — Emitir Relatório de Filmes Mais Locados

Este diagrama representa a interação entre o funcionário, a interface, o controlador de relatórios e os dados das locações.

### Objetos envolvidos

| Objeto | Responsabilidade |
|---|---|
| `funcionario:Funcionario` | Solicita a emissão do relatório. |
| `telaRelatorios:TelaRelatorios` | Apresenta os resultados. |
| `controleRelatorios:ControleRelatorios` | Coordena a geração do relatório. |
| `repositorioLocacoes:RepositorioLocacoes` | Fornece os dados das locações. |
| `relatorio:RelatorioFilmesMaisLocados` | Calcula e organiza os resultados. |

### Diagrama

```mermaid
flowchart TB
    F["funcionario:Funcionario"]
    T["telaRelatorios:TelaRelatorios"]
    C["controleRelatorios:ControleRelatorios"]
    R["repositorioLocacoes:RepositorioLocacoes"]
    L["locacoes: Colecao de Locacoes"]
    REL["relatorio:RelatorioFilmesMaisLocados"]

    F -->|"1: solicitarRelatorio()"| T
    T -->|"2: gerarRelatorio(filtros)"| C
    C -->|"3: consultarLocacoes(filtros)"| R
    R -->|"4: retornarLocacoes()"| L
    L -->|"5: fornecerDados()"| C
    C -->|"6: calcularQuantidadeLocacoes()"| REL
    REL -->|"7: ordenarPorQuantidade()"| REL
    REL -->|"8: retornarResultados()"| C
    C -->|"9: apresentarRelatorio()"| T
    T -->|"10: exibirResultados()"| F
```

### Descrição das mensagens

1. O funcionário solicita a emissão do relatório.
2. A interface encaminha a solicitação e os filtros informados.
3. O controlador consulta as locações registradas.
4. O repositório retorna as locações correspondentes aos filtros.
5. Os dados das locações são disponibilizados ao controlador.
6. O controlador solicita ao objeto de relatório o cálculo da quantidade de locações por filme.
7. O relatório organiza os filmes em ordem decrescente de quantidade de locações.
8. O objeto de relatório retorna os resultados calculados.
9. O controlador encaminha o resultado à interface.
10. A interface apresenta o relatório ao funcionário.

**Fluxo alternativo:** se não existirem locações que atendam aos filtros, o sistema apresenta uma mensagem informando que não há dados para gerar o relatório.

---

## 5. Considerações finais

Os três diagramas apresentam diferentes colaborações entre objetos:

- **DC-01 — Gerenciar Filmes:** demonstra a comunicação necessária para cadastrar um filme.
- **DC-02 — Realizar Locação:** demonstra a colaboração entre os objetos responsáveis por validar o sócio, verificar a disponibilidade e registrar uma locação.
- **DC-03 — Emitir Relatório:** demonstra como os dados das locações são consultados, processados e apresentados.

Os diagramas de comunicação complementam os diagramas de sequência, pois representam as mesmas interações sob uma perspectiva diferente: em vez de enfatizar as linhas de vida e o tempo, destacam os objetos participantes e as mensagens trocadas entre eles.

# Diagramas de Máquina de Estados — Sistema de Videolocadora

## 1. Objetivo

Os diagramas de máquina de estados descrevem os diferentes estados que um objeto pode assumir durante sua existência.

As transições entre estados acontecem em resposta a eventos, podendo depender de condições específicas e executar ações.

Neste sistema, serão apresentados três diagramas:

- ME-01 — Estados de uma Locação.
- ME-02 — Estados de um Filme.
- ME-03 — Estados de um Sócio.

---

## 2. ME-01 — Máquina de Estados de uma Locação

O diagrama representa o ciclo de vida de uma locação, desde sua criação até sua finalização ou cancelamento.

### Estados

| Estado | Descrição |
|---|---|
| `EmElaboracao` | A locação está sendo preenchida e ainda não foi confirmada. |
| `Confirmada` | A locação foi validada e registrada. |
| `EmAndamento` | Os filmes estão sob responsabilidade do sócio. |
| `Finalizada` | Todos os filmes foram devolvidos. |
| `Cancelada` | A locação foi cancelada antes de sua conclusão. |

### Diagrama

```mermaid
stateDiagram-v2
    [*] --> EmElaboracao: iniciarLocacao()

    EmElaboracao --> EmElaboracao: adicionarItem()
    EmElaboracao --> EmElaboracao: removerItem()

    EmElaboracao --> Confirmada: confirmarLocacao() [dadosValidos]
    EmElaboracao --> Cancelada: cancelarLocacao()

    Confirmada --> EmAndamento: registrarRetirada()

    EmAndamento --> Finalizada: devolverTodosOsFilmes()

    Finalizada --> [*]
    Cancelada --> [*]
```

### Descrição das transições

1. **Iniciar locação:** cria uma nova locação no estado `EmElaboracao`.
2. **Adicionar item:** inclui um filme na locação.
3. **Remover item:** retira um filme da locação.
4. **Confirmar locação:** após validar o sócio e a disponibilidade dos filmes, a locação passa para `Confirmada`.
5. **Cancelar locação:** permite cancelar uma locação ainda não confirmada.
6. **Registrar retirada:** indica que os filmes foram entregues ao sócio e a locação passa para `EmAndamento`.
7. **Devolver todos os filmes:** encerra a locação e altera seu estado para `Finalizada`.

**Regra de negócio:** uma locação somente pode ser confirmada quando o sócio estiver apto a realizar locações e todos os filmes selecionados estiverem disponíveis.

---

## 3. ME-02 — Máquina de Estados de um Filme

Este diagrama representa a situação de disponibilidade de um filme no acervo.

Para este exemplo, considera-se que a classe `Filme` controla a quantidade de unidades disponíveis, e não cada exemplar individualmente.

### Estados

| Estado | Descrição |
|---|---|
| `Disponivel` | Existe pelo menos uma unidade disponível para locação. |
| `Indisponivel` | Todas as unidades estão atualmente locadas. |
| `Inativo` | O filme foi retirado do catálogo para novas locações. |

### Diagrama

```mermaid
stateDiagram-v2
    [*] --> Disponivel: cadastrarFilme() [quantidadeTotal > 0]

    Disponivel --> Indisponivel: locarUltimaUnidade()
    Indisponivel --> Disponivel: devolverUnidade()

    Disponivel --> Inativo: desativarFilme()
    Indisponivel --> Inativo: desativarFilme()

    Inativo --> Disponivel: reativarFilme() [quantidadeDisponivel > 0]
    Inativo --> Indisponivel: reativarFilme() [quantidadeDisponivel == 0]

    Disponivel --> [*]
    Indisponivel --> [*]
    Inativo --> [*]
```

### Descrição das transições

1. **Cadastrar filme:** o filme entra no acervo como disponível, desde que exista pelo menos uma unidade.
2. **Locar última unidade:** quando a última unidade disponível é locada, o filme passa para `Indisponivel`.
3. **Devolver unidade:** quando uma unidade é devolvida, o filme volta para `Disponivel`.
4. **Desativar filme:** impede que novas locações sejam realizadas com aquele título.
5. **Reativar filme:** devolve o filme ao catálogo, considerando sua quantidade disponível.

**Regra de negócio:** um filme não pode ser incluído em uma nova locação quando estiver indisponível ou inativo.

---

## 4. ME-03 — Máquina de Estados de um Sócio

Este diagrama representa a situação cadastral de um sócio e sua possibilidade de realizar locações.

### Estados

| Estado | Descrição |
|---|---|
| `Ativo` | O sócio está cadastrado e apto a realizar locações, desde que não possua outras restrições. |
| `Bloqueado` | O sócio está temporariamente impedido de realizar novas locações. |
| `Inativo` | O cadastro do sócio foi desativado. |

### Diagrama

```mermaid
stateDiagram-v2
    [*] --> Ativo: cadastrarSocio()

    Ativo --> Bloqueado: aplicarBloqueio()
    Bloqueado --> Ativo: removerBloqueio()

    Ativo --> Inativo: desativarCadastro()
    Bloqueado --> Inativo: desativarCadastro()

    Inativo --> Ativo: reativarCadastro() [semPendencias]

    Ativo --> [*]
    Bloqueado --> [*]
    Inativo --> [*]
```

### Descrição das transições

1. **Cadastrar sócio:** cria um novo cadastro no estado `Ativo`.
2. **Aplicar bloqueio:** impede temporariamente que o sócio realize novas locações.
3. **Remover bloqueio:** restabelece a possibilidade de realizar locações.
4. **Desativar cadastro:** altera a situação cadastral para `Inativo`.
5. **Reativar cadastro:** permite que um sócio inativo volte a utilizar o sistema, desde que não existam pendências impeditivas.

**Regra de negócio:** somente sócios ativos e sem restrições podem realizar novas locações.

---

## 5. Considerações finais

Os diagramas demonstram como os objetos principais do sistema mudam de estado durante sua utilização.

| Diagrama | Objeto | O que representa |
|---|---|---|
| ME-01 | Locação | Ciclo de vida de uma locação. |
| ME-02 | Filme | Disponibilidade das unidades de um filme. |
| ME-03 | Sócio | Situação cadastral e restrições do sócio. |

Esses diagramas ajudam a identificar transições permitidas e impedir operações inválidas, contribuindo para a implementação das regras de negócio.

**Observação sobre o escopo:** o exercício inicial não especificou os processos de devolução, bloqueio de sócios ou desativação de filmes. Eles foram utilizados aqui como extensões plausíveis para demonstrar os ciclos de vida. Caso o sistema seja limitado estritamente aos casos de uso originais, essas funcionalidades precisam ser tratadas como propostas, não como requisitos já definidos.

# Diagramas de Atividade — Sistema de Videolocadora

## 1. Objetivo

Os diagramas de atividade representam o comportamento dinâmico do sistema por meio de fluxos de ações e decisões.

Eles permitem visualizar a sequência de atividades necessárias para executar uma funcionalidade, incluindo caminhos alternativos, condições e possíveis interrupções.

---

## 2. DA-01 — Gerenciar Filmes

Este diagrama representa o processo de cadastro de um filme pelo funcionário, incluindo a validação das informações e a verificação de duplicidade.

### Diagrama

```mermaid
flowchart TD
    INICIO((Início))
    A["Funcionário acessa o gerenciamento de filmes"]
    B["Selecionar opção cadastrar filme"]
    C["Informar dados do filme"]
    D["Sistema valida os dados"]
    E{"Dados válidos?"}
    F["Exibir mensagem de erro"]
    G["Corrigir dados"]
    H["Consultar filme no cadastro"]
    I{"Filme já cadastrado?"}
    J["Informar que o filme já existe"]
    K["Criar registro do filme"]
    L["Salvar filme"]
    M["Exibir confirmação do cadastro"]
    FIM((Fim))

    INICIO --> A
    A --> B
    B --> C
    C --> D
    D --> E

    E -- Não --> F
    F --> G
    G --> C

    E -- Sim --> H
    H --> I

    I -- Sim --> J
    J --> C

    I -- Não --> K
    K --> L
    L --> M
    M --> FIM
```

### Descrição do fluxo

1. O funcionário acessa o gerenciamento de filmes.
2. Seleciona a opção de cadastrar um novo filme.
3. Informa os dados necessários.
4. O sistema valida as informações.
5. Se os dados forem inválidos, o sistema apresenta uma mensagem e permite a correção.
6. Se forem válidos, o sistema verifica se o filme já está cadastrado.
7. Caso exista duplicidade, o funcionário é informado e pode corrigir os dados.
8. Caso não exista, o sistema cria e salva o registro.
9. O sistema apresenta a confirmação do cadastro.

---

## 3. DA-02 — Gerenciar Sócios

Este diagrama representa o cadastro de um novo sócio, incluindo a validação dos dados e a verificação de duplicidade.

### Diagrama

```mermaid
flowchart TD
    INICIO((Início))
    A["Funcionário acessa o gerenciamento de sócios"]
    B["Selecionar opção cadastrar sócio"]
    C["Informar dados pessoais"]
    D["Validar dados do sócio"]
    E{"Dados válidos?"}
    F["Exibir erros encontrados"]
    G["Corrigir informações"]
    H["Consultar cadastro pelo CPF"]
    I{"CPF já cadastrado?"}
    J["Informar existência de cadastro"]
    K["Criar registro do sócio"]
    L["Salvar cadastro"]
    M["Exibir confirmação"]
    FIM((Fim))

    INICIO --> A
    A --> B
    B --> C
    C --> D
    D --> E

    E -- Não --> F
    F --> G
    G --> C

    E -- Sim --> H
    H --> I

    I -- Sim --> J
    J --> C

    I -- Não --> K
    K --> L
    L --> M
    M --> FIM
```

### Descrição do fluxo

1. O funcionário acessa o gerenciamento de sócios.
2. Seleciona a opção de cadastro.
3. Informa os dados pessoais do sócio.
4. O sistema verifica se as informações são válidas.
5. Caso existam erros, o funcionário recebe uma mensagem e pode corrigir os dados.
6. Após a validação, o sistema consulta o CPF para verificar a existência de outro cadastro.
7. Se o CPF já estiver cadastrado, o sistema informa a duplicidade.
8. Caso contrário, o sistema cria e salva o cadastro.
9. O sistema apresenta a confirmação da operação.

---

## 4. DA-03 — Realizar Locação

Este diagrama representa o processo de realização de uma locação, desde a identificação do sócio até a confirmação do registro.

### Diagrama

```mermaid
flowchart TD
    INICIO((Início))
    A["Funcionário inicia uma nova locação"]
    B["Informar identificação do sócio"]
    C["Consultar cadastro do sócio"]
    D{"Sócio cadastrado?"}
    E["Informar que o sócio não existe"]
    F{"Sócio está apto a locar?"}
    G["Informar restrição do sócio"]
    H["Selecionar filme"]
    I["Consultar disponibilidade do filme"]
    J{"Filme disponível?"}
    K["Informar indisponibilidade"]
    L["Adicionar filme à locação"]
    M{"Deseja adicionar outro filme?"}
    N{"Existem filmes selecionados?"}
    O["Apresentar resumo da locação"]
    P{"Funcionário confirma?"}
    Q["Registrar locação"]
    R["Atualizar disponibilidade dos filmes"]
    S["Exibir confirmação da locação"]
    T["Cancelar operação"]
    FIM((Fim))

    INICIO --> A
    A --> B
    B --> C
    C --> D

    D -- Não --> E
    E --> FIM

    D -- Sim --> F
    F -- Não --> G
    G --> FIM

    F -- Sim --> H
    H --> I
    I --> J

    J -- Não --> K
    K --> M

    J -- Sim --> L
    L --> M

    M -- Sim --> H
    M -- Não --> N

    N -- Não --> T
    N -- Sim --> O

    O --> P
    P -- Não --> T
    P -- Sim --> Q

    Q --> R
    R --> S
    S --> FIM

    T --> FIM
```

### Descrição do fluxo

1. O funcionário inicia uma locação.
2. Informa a identificação do sócio.
3. O sistema consulta o cadastro.
4. Se o sócio não existir, a operação é interrompida.
5. Caso exista, o sistema verifica se ele está apto a realizar locações.
6. Se houver restrições, o sistema informa o motivo e interrompe a operação.
7. Estando apto, o funcionário seleciona os filmes desejados.
8. O sistema consulta a disponibilidade de cada filme.
9. Se o filme estiver indisponível, ele não será adicionado.
10. Se estiver disponível, será incluído na locação.
11. O funcionário pode continuar adicionando filmes ou encerrar a seleção.
12. O sistema apresenta o resumo da locação.
13. O funcionário confirma ou cancela a operação.
14. Se confirmar, o sistema registra a locação e atualiza a disponibilidade.
15. O sistema apresenta a confirmação.

**Regra de negócio:** uma locação não pode ser confirmada sem pelo menos um filme selecionado, e todos os filmes incluídos devem estar disponíveis no momento da confirmação.

---

## 5. DA-04 — Emitir Relatório de Filmes Mais Locados

Este diagrama representa o processo de geração do relatório, desde a solicitação do funcionário até a apresentação dos resultados.

### Diagrama

```mermaid
flowchart TD
    INICIO((Início))
    A["Funcionário acessa os relatórios"]
    B["Selecionar relatório de filmes mais locados"]
    C["Informar filtros desejados"]
    D["Consultar locações registradas"]
    E{"Existem locações para os filtros?"}
    F["Informar ausência de dados"]
    G["Agrupar locações por filme"]
    H["Calcular quantidade de locações"]
    I["Ordenar filmes por quantidade"]
    J["Gerar relatório"]
    K["Exibir relatório"]
    L{"Deseja exportar?"}
    M["Gerar arquivo do relatório"]
    N["Disponibilizar arquivo"]
    FIM((Fim))

    INICIO --> A
    A --> B
    B --> C
    C --> D
    D --> E

    E -- Não --> F
    F --> FIM

    E -- Sim --> G
    G --> H
    H --> I
    I --> J
    J --> K
    K --> L

    L -- Sim --> M
    M --> N
    N --> FIM

    L -- Não --> FIM
```

### Descrição do fluxo

1. O funcionário acessa a área de relatórios.
2. Seleciona o relatório de filmes mais locados.
3. Informa os filtros desejados, quando aplicável.
4. O sistema consulta as locações registradas.
5. Se não houver registros correspondentes, o sistema informa a ausência de dados.
6. Caso existam registros, o sistema agrupa as locações por filme.
7. Calcula a quantidade de locações de cada filme.
8. Ordena os filmes em ordem decrescente de quantidade.
9. Gera e apresenta o relatório.
10. O funcionário pode solicitar a exportação do resultado.
11. Se desejar, o sistema gera e disponibiliza o arquivo.

---

## 6. Considerações finais

Os diagramas de atividade demonstram os principais fluxos de trabalho do sistema:

| Diagrama | Funcionalidade | Principal fluxo representado |
|---|---|---|
| DA-01 | Gerenciar Filmes | Cadastro e validação de filmes. |
| DA-02 | Gerenciar Sócios | Cadastro e validação de sócios. |
| DA-03 | Realizar Locação | Seleção, validação e registro de locações. |
| DA-04 | Emitir Relatório | Consulta, processamento e apresentação de resultados. |

Os diagramas apresentados são representações dos fluxos principais e alternativos dos casos de uso. Eles ajudam a compreender a lógica das operações antes da implementação.

**Observação:** os processos de devolução, exportação de relatórios e filtros específicos foram considerados extensões ou detalhes de implementação. Devem ser confirmados como requisitos caso façam parte do escopo definitivo do sistema.

# Diagrama de Visão Geral de Interação — Sistema de Videolocadora

## 1. Objetivo

O diagrama de visão geral de interação apresenta uma visão abrangente das interações que acontecem durante a utilização do sistema.

Ele utiliza elementos de diagramas de atividade para representar o fluxo de controle e elementos de interação para representar operações detalhadas em outros diagramas.

Neste exercício, o diagrama apresentará o fluxo geral de utilização da videolocadora, incluindo o gerenciamento do acervo, o gerenciamento de sócios, a realização de locações e a emissão de relatórios.

## 2. Interações consideradas

| Identificador | Interação | Referência |
|---|---|---|
| I1 | Gerenciar filmes | Diagrama de sequência de gerenciamento de filmes |
| I2 | Gerenciar gêneros, categorias e atores | Interação de gerenciamento do acervo |
| I3 | Gerenciar sócios | Diagrama de sequência de gerenciamento de sócios |
| I4 | Realizar locação | Diagrama de sequência de realização de locação |
| I5 | Emitir relatório de filmes mais locados | Diagrama de sequência de emissão de relatório |

## 3. Diagrama geral

```mermaid
flowchart TD
    INICIO((Início))
    A["Funcionário acessa o sistema"]
    B{"Selecionar funcionalidade"}

    I1(["ref I1: Gerenciar filmes"])
    I2(["ref I2: Gerenciar gêneros, categorias e atores"])
    I3(["ref I3: Gerenciar sócios"])
    I4(["ref I4: Realizar locação"])
    I5(["ref I5: Emitir relatório de filmes mais locados"])

    C{"Deseja realizar outra operação?"}
    FIM((Fim))

    INICIO --> A
    A --> B

    B --> I1
    B --> I2
    B --> I3
    B --> I4
    B --> I5

    I1 --> C
    I2 --> C
    I3 --> C
    I4 --> C
    I5 --> C

    C -- Sim --> B
    C -- Não --> FIM
```

## 4. Descrição do fluxo

1. O funcionário inicia o acesso ao sistema.
2. O sistema apresenta as funcionalidades disponíveis.
3. O funcionário seleciona uma funcionalidade.
4. O sistema executa a interação correspondente:
   - Gerenciar filmes;
   - Gerenciar gêneros, categorias e atores;
   - Gerenciar sócios;
   - Realizar locação;
   - Emitir relatório de filmes mais locados.
5. Após a conclusão da operação, o funcionário pode selecionar outra funcionalidade.
6. Caso não deseje realizar outra operação, o fluxo é encerrado.

## 5. Detalhamento das interações

Cada interação representada no diagrama geral pode ser detalhada em seu próprio diagrama de sequência.

### I1 — Gerenciar filmes

Representa as operações de cadastro, consulta, atualização e exclusão de filmes.

### I2 — Gerenciar gêneros, categorias e atores

Representa a manutenção das informações complementares utilizadas na classificação e identificação dos filmes.

### I3 — Gerenciar sócios

Representa as operações de cadastro, consulta, atualização e exclusão ou inativação de sócios.

### I4 — Realizar locação

Representa a identificação do sócio, a seleção dos filmes, a verificação de disponibilidade e a confirmação da locação.

### I5 — Emitir relatório de filmes mais locados

Representa a consulta dos registros de locações, o processamento das informações e a apresentação do relatório.

## 6. Considerações finais

O diagrama de visão geral de interação permite compreender como as principais funcionalidades do sistema se relacionam dentro de um fluxo mais amplo.

Diferentemente dos diagramas de sequência individuais, que detalham as mensagens trocadas entre objetos, este diagrama oferece uma visão de alto nível das interações que compõem o sistema.

# Diagrama de Componentes — Sistema de Videolocadora

## 1. Objetivo

O diagrama de componentes apresenta a estrutura do sistema a partir de seus componentes de software e dos relacionamentos entre eles.

Cada componente representa uma parte modular do sistema, responsável por um conjunto de funcionalidades específicas.

A organização proposta busca separar responsabilidades, facilitar a manutenção e permitir a evolução independente dos módulos.

## 2. Componentes do sistema

O sistema será organizado nos seguintes componentes:

| Componente | Responsabilidade |
|---|---|
| Interface do Sistema | Disponibilizar as funcionalidades para o funcionário. |
| Gerenciamento de Filmes | Cadastrar, consultar, atualizar e excluir filmes. |
| Gerenciamento de Gêneros, Categorias e Atores | Manter os dados complementares do acervo. |
| Gerenciamento de Sócios | Administrar os cadastros de sócios. |
| Gerenciamento de Locações | Controlar as operações de locação. |
| Relatórios | Gerar relatórios administrativos. |
| Persistência de Dados | Intermediar o acesso e a gravação das informações. |
| Banco de Dados | Armazenar os dados permanentes do sistema. |

## 3. Diagrama geral de componentes

```mermaid id="t5p1s8"
flowchart TB
    U["Funcionário"]

    subgraph Sistema["Sistema de Videolocadora"]
        UI["Interface do Sistema"]

        subgraph Modulos["Módulos Funcionais"]
            FILMES["Gerenciamento de Filmes"]
            ACERVO["Gerenciamento de Gêneros, Categorias e Atores"]
            SOCIOS["Gerenciamento de Sócios"]
            LOCACOES["Gerenciamento de Locações"]
            RELATORIOS["Relatórios"]
        end

        PERSISTENCIA["Persistência de Dados"]
    end

    BD[("Banco de Dados")]

    U --> UI

    UI --> FILMES
    UI --> ACERVO
    UI --> SOCIOS
    UI --> LOCACOES
    UI --> RELATORIOS

    LOCACOES --> SOCIOS
    LOCACOES --> FILMES

    RELATORIOS --> LOCACOES

    FILMES --> PERSISTENCIA
    ACERVO --> PERSISTENCIA
    SOCIOS --> PERSISTENCIA
    LOCACOES --> PERSISTENCIA
    RELATORIOS --> PERSISTENCIA

    PERSISTENCIA --> BD
```

## 4. Descrição dos relacionamentos

### Interface do Sistema

É o ponto de entrada para os funcionários. Recebe as solicitações e encaminha as operações aos módulos responsáveis.

### Gerenciamento de Filmes

Disponibiliza as funcionalidades de manutenção dos filmes. Depende do componente de persistência para consultar e armazenar informações.

### Gerenciamento de Gêneros, Categorias e Atores

Mantém os dados utilizados para classificar e descrever os filmes. Também utiliza a persistência de dados.

### Gerenciamento de Sócios

Responsável pelas operações relacionadas aos cadastros dos sócios.

### Gerenciamento de Locações

Depende das informações dos sócios e dos filmes para validar e registrar uma locação. Também utiliza a persistência de dados para armazenar as operações.

### Relatórios

Consulta os dados das locações para calcular e apresentar os filmes mais locados.

### Persistência de Dados

Centraliza o acesso aos dados permanentes, evitando que cada módulo precise implementar diretamente a comunicação com o banco de dados.

### Banco de Dados

Armazena as informações dos filmes, gêneros, categorias, atores, sócios, funcionários, locações e respectivos itens.

## 5. Diagrama detalhado da arquitetura

O diagrama seguinte apresenta uma divisão em camadas, separando a interface, a lógica de negócio e o acesso aos dados.

```mermaid id="m3n8q2"
flowchart TB
    subgraph Apresentacao["Camada de Apresentação"]
        UI["Interface do Sistema"]
    end

    subgraph Negocio["Camada de Negócio"]
        F["Serviço de Filmes"]
        G["Serviço de Gêneros, Categorias e Atores"]
        S["Serviço de Sócios"]
        L["Serviço de Locações"]
        R["Serviço de Relatórios"]
    end

    subgraph Dados["Camada de Persistência"]
        RF["Repositório de Filmes"]
        RG["Repositório de Gêneros, Categorias e Atores"]
        RS["Repositório de Sócios"]
        RL["Repositório de Locações"]
        DB[("Banco de Dados")]
    end

    UI --> F
    UI --> G
    UI --> S
    UI --> L
    UI --> R

    L --> S
    L --> F
    R --> RL
    R --> RF

    F --> RF
    G --> RG
    S --> RS
    L --> RL

    RF --> DB
    RG --> DB
    RS --> DB
    RL --> DB
```

## 6. Considerações finais

A arquitetura proposta divide o sistema em componentes com responsabilidades bem definidas.

Essa organização permite:

- Separar a interface das regras de negócio.
- Evitar duplicação de código entre funcionalidades.
- Centralizar o acesso aos dados.
- Facilitar a manutenção e a implementação de novos módulos.
- Permitir que novos relatórios e funcionalidades sejam adicionados com menor impacto sobre os demais componentes.

**Observação:** os componentes e serviços apresentados são uma proposta arquitetural para o exercício. Eles não foram definidos explicitamente nos requisitos iniciais. O diagrama representa uma possível organização da implementação, não uma descrição de um sistema já construído.

# Diagrama de Implementação — Sistema de Videolocadora

## 1. Objetivo

O diagrama de implementação representa a distribuição dos componentes de software nos dispositivos físicos ou ambientes de execução.

Ele permite visualizar onde o sistema será executado, onde os dados serão armazenados e como os dispositivos se comunicam.

## 2. Nós de implementação

| Nó | Descrição |
|---|---|
| Computador do Funcionário | Máquina utilizada pelo funcionário para acessar o sistema. |
| Ambiente de Execução | Sistema operacional e ambiente necessários para executar a aplicação. |
| Aplicação da Videolocadora | Programa responsável por disponibilizar as funcionalidades do sistema. |
| Servidor de Banco de Dados | Máquina responsável por executar o sistema gerenciador de banco de dados. |
| Banco de Dados | Armazena as informações permanentes do sistema. |

## 3. Diagrama geral de implementação

```mermaid
flowchart TB
    subgraph Cliente["Nó: Computador do Funcionário"]
        SO1["Sistema Operacional"]
        subgraph App["Ambiente de Execução"]
            SISTEMA["videolocadora.exe"]
        end
        SO1 --> SISTEMA
    end

    subgraph Servidor["Nó: Servidor de Banco de Dados"]
        SO2["Sistema Operacional"]
        SGBD["SGBD"]
        BD[("Banco de Dados: Videolocadora")]
        SO2 --> SGBD
        SGBD --> BD
    end

    FUNC["Funcionário"] --> SISTEMA
    SISTEMA <-->|"Conexão de rede / SQL"| SGBD
```

## 4. Descrição dos elementos

### Computador do Funcionário

Dispositivo utilizado para acessar as funcionalidades do sistema, como cadastrar filmes, gerenciar sócios, realizar locações e emitir relatórios.

### Aplicação da Videolocadora

Artefato de software instalado no computador do funcionário. Contém os módulos funcionais do sistema.

### Sistema Operacional

Ambiente responsável por gerenciar os recursos do computador e permitir a execução da aplicação.

### Servidor de Banco de Dados

Máquina responsável por hospedar o SGBD e atender às solicitações de acesso aos dados enviadas pela aplicação.

### SGBD

Sistema Gerenciador de Banco de Dados responsável por executar consultas, inserções, atualizações e exclusões.

### Banco de Dados

Estrutura lógica que armazena as informações do sistema, incluindo filmes, gêneros, categorias, atores, sócios, funcionários e locações.

## 5. Artefatos implantados

| Artefato | Local de implantação | Finalidade |
|---|---|---|
| `videolocadora.exe` | Computador do Funcionário | Executar o sistema. |
| `videolocadora.sql` | Servidor de Banco de Dados | Definição da estrutura do banco de dados, caso utilizado como script de instalação. |
| Banco de dados `videolocadora` | SGBD | Armazenar os dados da aplicação. |

## 6. Considerações finais

A arquitetura apresentada utiliza dois nós principais: o computador do funcionário e o servidor de banco de dados.

A aplicação é executada localmente, enquanto os dados são armazenados em um servidor separado. Essa separação permite centralizar os dados e possibilitar que diferentes computadores utilizem a mesma base.

**Observação:** essa é uma proposta de implantação. O exercício não especifica se a aplicação será desktop, web ou móvel, nem qual SGBD será utilizado. Por isso, os nomes dos artefatos e a infraestrutura são exemplos ilustrativos, não requisitos obrigatórios.

# Diagrama de Estrutura Composta — Sistema de Videolocadora

## 1. Objetivo

O diagrama de estrutura composta apresenta a organização interna de um elemento do sistema, permitindo visualizar suas partes, portas, interfaces e conectores.

Diferentemente do diagrama de classes, que apresenta a estrutura estática das classes e seus relacionamentos, o diagrama de estrutura composta detalha como um elemento é constituído internamente e como suas partes colaboram.

## 2. Elemento escolhido: Gerenciamento de Locações

O componente Gerenciamento de Locações será detalhado por meio das seguintes partes internas:

| Parte | Responsabilidade |
|---|---|
| Interface de Locação | Receber as solicitações do funcionário. |
| Controlador de Locação | Coordenar o processo de locação. |
| Serviço de Sócios | Consultar e validar o sócio. |
| Serviço de Filmes | Consultar e verificar a disponibilidade dos filmes. |
| Serviço de Persistência | Registrar e recuperar as informações da locação. |

## 3. Diagrama de estrutura composta

```mermaid id="c8m4v2"
flowchart TB
    subgraph GL["Componente: Gerenciamento de Locações"]
        direction TB

        subgraph Entrada["Entrada"]
            UI["Interface de Locação"]
        end

        subgraph Controle["Coordenação"]
            CTRL["Controlador de Locação"]
        end

        subgraph Servicos["Serviços internos"]
            SOC["Serviço de Sócios"]
            FIL["Serviço de Filmes"]
            PER["Serviço de Persistência"]
        end

        UI -->|"Solicitações"| CTRL
        CTRL -->|"Validar sócio"| SOC
        CTRL -->|"Verificar disponibilidade"| FIL
        CTRL -->|"Registrar locação"| PER
        FIL -->|"Consultar dados"| PER
        SOC -->|"Consultar dados"| PER
    end

    FUNC["Funcionário"] --> UI
    PER --> BD[("Banco de Dados")]
```

## 4. Descrição das partes internas

### Interface de Locação

Responsável por apresentar as operações disponíveis ao funcionário, como iniciar uma locação, selecionar filmes e confirmar a operação.

### Controlador de Locação

Coordena a execução das operações. Recebe as solicitações da interface, solicita a validação do sócio, verifica a disponibilidade dos filmes e determina quando a locação pode ser registrada.

### Serviço de Sócios

Consulta os dados do sócio e verifica se ele está apto a realizar uma locação.

### Serviço de Filmes

Consulta os filmes selecionados e verifica se existe disponibilidade para locação.

### Serviço de Persistência

Responsável por armazenar e recuperar os dados necessários para o funcionamento do módulo.

## 5. Fluxo de comunicação entre as partes

1. O funcionário solicita uma nova locação pela interface.
2. A interface encaminha a solicitação ao controlador.
3. O controlador solicita a validação do sócio.
4. O serviço de sócios consulta os dados necessários.
5. O controlador solicita a verificação da disponibilidade dos filmes.
6. O serviço de filmes consulta as informações do acervo.
7. Após as validações, o controlador solicita o registro da locação.
8. O serviço de persistência armazena os dados da operação.

## 6. Considerações finais

O diagrama demonstra como o módulo de gerenciamento de locações pode ser dividido em partes menores, cada uma com uma responsabilidade específica.

Essa divisão facilita a manutenção, reduz o acoplamento e permite que cada parte seja desenvolvida e testada separadamente.

**Observação:** os serviços internos apresentados são uma proposta arquitetural. Eles não foram definidos explicitamente nos requisitos iniciais nem no primeiro diagrama de classes. O fluxo também é uma simplificação: em uma implementação real, as interfaces e os conectores devem definir os contratos de comunicação entre as partes.

# Diagrama de Tempo — Sistema de Videolocadora

## 1. Objetivo

O diagrama de tempo representa o comportamento de elementos do sistema em função do tempo, mostrando como seus estados e valores mudam durante a execução de um processo.

Diferentemente do diagrama de sequência, que enfatiza a ordem das mensagens trocadas entre objetos, o diagrama de tempo enfatiza a evolução temporal dos estados e valores.

## 2. Cenário escolhido: Realizar Locação

O cenário representa um funcionário realizando uma locação para um sócio.

Serão acompanhados três elementos:

| Elemento | Estados ou valores |
|---|---|
| Locação | Não iniciada, Em elaboração, Confirmada, Cancelada |
| Sócio | Não verificado, Apto, Não apto |
| Disponibilidade do filme | Disponível, Indisponível |

## 3. Diagrama de tempo

```mermaid
---
config:
  theme: neutral
---
sequenceDiagram
    participant S as Sócio
    participant F as Filme
    participant L as Locação

    Note over S,L: t0 — Início do processo
    Note over L: Não iniciada

    Note over L: t1 — Funcionário inicia a locação
    L->>L: Em elaboração

    Note over S: t2 — Validação do sócio
    S->>L: Sócio apto

    Note over F: t3 — Verificação de disponibilidade
    F->>L: Filme disponível

    Note over L: t4 — Confirmação da locação
    L->>L: Confirmada

    Note over F: t5 — Atualização da disponibilidade
    F->>F: Quantidade disponível reduzida
```

## 4. Evolução temporal dos elementos

| Momento | Locação | Sócio | Filme |
|---|---|---|---|
| t0 | Não iniciada | Não verificado | Disponível |
| t1 | Em elaboração | Não verificado | Disponível |
| t2 | Em elaboração | Apto | Disponível |
| t3 | Em elaboração | Apto | Disponível |
| t4 | Confirmada | Apto | Disponível |
| t5 | Confirmada | Apto | Disponibilidade reduzida |

## 5. Interpretação do diagrama

1. **t0 — Início:** ainda não existe uma locação em andamento.
2. **t1 — Elaboração:** o funcionário inicia o processo de locação.
3. **t2 — Validação:** o sistema verifica se o sócio está apto a realizar a locação.
4. **t3 — Disponibilidade:** o sistema verifica se o filme possui exemplares disponíveis.
5. **t4 — Confirmação:** após as validações, a locação é confirmada.
6. **t5 — Atualização:** a quantidade disponível do filme é reduzida para refletir a locação.

## 6. Considerações finais

O diagrama permite visualizar a evolução dos estados dos elementos envolvidos na realização de uma locação.

Ele ajuda a identificar em qual momento cada elemento muda de estado e a relação temporal entre essas mudanças.

**Observação:** os momentos t0 a t5 representam etapas conceituais, não durações reais. O exemplo utiliza uma representação simplificada em Mermaid. O Mermaid não possui suporte nativo completo à notação UML de temporização; portanto, o desenho acima é ilustrativo, não um diagrama de temporização UML formal.
