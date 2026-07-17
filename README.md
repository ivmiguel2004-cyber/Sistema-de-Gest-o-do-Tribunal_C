# Sistema-de-Gest-o-do-Tribunal_C
# SGT - Sistema de Gestão do Tribunal

O SGT é um sistema desenvolvido em linguagem C para a gestão de informações relacionadas a um tribunal. A aplicação permite organizar dados de pessoas, processos, tipos de processos, audiências e utilizadores, facilitando o controlo e a consulta das informações registadas.
O sistema foi desenvolvido no âmbito da disciplina de Fundamentos de Programação I, com o tema Gestão de um Tribunal.

## Objectivo
O objectivo do sistema é permitir o registo, consulta, edição e organização dos principais dados usados na gestão de um tribunal.

Nesta versão, o sistema apresenta três opções de tribunal:
- Tribunal Supremo
- Tribunal da Relação
- Tribunal de Comarca

Apenas o Tribunal de Comarca está activo. Os outros tribunais aparecem como opções em desenvolvimento.
## Funcionalidades:
- Login de utilizadores
- Gestão de pessoas
- Gestão de processos
- Gestão de tipos de processos
- Gestão de audiências
- Gestão de utilizadores
- Controlo de acesso por tipo de utilizador
- Armazenamento local dos dados em ficheiros

## Entidades Principais

### Pessoa
Representa as pessoas cadastradas no sistema, guardando dados como nome, tipo de pessoa, BI, morada, género, nacionalidade, data de nascimento e telefone.

### Processo
Representa os processos registados no tribunal, incluindo o tipo de processo, data de cadastro, estado do processo, descrição, acusação e observação.

### Tipo de Processo
Representa os tipos de processos que podem ser usados no cadastro dos processos.

### Audiência
Representa as audiências associadas aos processos, contendo informações como data, hora, sala, juiz e resultado.

### Utilizador
Representa os utilizadores que podem aceder ao sistema, de acordo com o nível de acesso definido.

## Persistência de Dados
Os dados do sistema são guardados em ficheiros locais, permitindo que as informações continuem disponíveis depois de fechar o programa.

## Tecnologias Utilizadas
- Linguagem C
- Dev-C++

## Autor
Ivandro Miguel  
