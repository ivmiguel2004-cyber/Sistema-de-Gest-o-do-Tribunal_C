/***********************
FileName: Analise.c
Objectivo: Analise do Projecto
Tema: Gestao de um Tribunal
Nome: Ivandro Miguel
N. 34296
Data do Ficheiro: 12.02.2026
*************************/

/*
1. Descricao do projecto:
Implementar um sistema capaz de organizar, gerenciar processos e informacoes de um tribunal


2. Menus
		2.0 - MENU INICIAL
			1 - ENTRAR NO SISTEMA
			0 - SAIR

		2.1 - MENU PRINCIPAL (TRIBUNAIS)
			1 - TRIBUNAL SUPREMO
			2 - TRIBUNAL DA RELACAO
			3 - TRIBUNAL DE COMARCA
			0 - VOLTAR

		2.2 - MENU TRIBUNAL COMARCA
			1 - GESTAO DE PESSOAS
    		2 - GESTAO DE PROCESSOS
    		3 - TIPOS DE PROCESSOS
    		4 - GESTAO DE AUDIENCIAS
    		5 - GERENCIAR USUARIOS (ADMIN)
    		0 - VOLTAR

	 2.2.1 - MENU GESTAO DE PESSOAS 
				1 - CADASTRAR 
            	2 - PESQUISAR POR ID 
            	3 - APAGAR POR ID 
            	4 - EDITAR POR ID 
				5 - LISTAR TODAS
				6 - VOLTAR
				0 - SAIR 
				
	 2.2.2 - MENU GESTAO DE PROCESSOS
		        1 - CADASTRAR 
            	2 - PESQUISAR POR ID
           		3 - LISTAR TODOS 
           		4 - VOLTAR
           		0 - SAIR
			
	 2.2.3 - MENU TIPOS DE PROCESSOS
		    	1 - CADASTRAR
            	2 - LISTAR TIPOS  
           		3 - PESQUISAR TIPO
           		4 - ESTATISTICAS
           		5 - VOLTAR
           		0 - SAIR

	  2.2.4 - MENU GESTAO DE AUDIENCIAS 
				1 - MARCAR AUDIENCIA
        		2 - LISTAR AUDIENCIAS
        		3 - PESQUISAR AUDIENCIAS
        		4 - AUDIENCIAS HOJE
        		5 - RELATORIO MENSAL
        		6 - VOLTAR
        		0 - SAIR
        		
	  2.2.5 - MENU GERENCIAR USUARIOS (ADMIN)
				1 - CADASTRAR NOVO USUARIO
				2 - LISTAR USUARIOS
				3 - REMOVER USUARIO
				4 - VOLTAR
           	
						
3. Entidades
 
		-------------------------------------------------
		ENTIDADE: PESSOA
		-------------------------------------------------
		Ficheiro: pessoas.dat
		Campos:
			int id;
			char nomePessoa[100];
			int idTipoPessoa;
			char biPessoa[20];
			char morada[200];
			char genero[20];
			char nacionalidade[50];
			char dataNascimentoPessoa[11];
			char telefonePessoa[15];

		-------------------------------------------------
		ENTIDADE: TIPO PROCESSO
		-------------------------------------------------
		Ficheiro: tipos_processo.dat
		Campos:
			int id;
			char nome[100];
			char descricao[300];
			
		-------------------------------------------------
		ENTIDADE: PROCESSO
		-------------------------------------------------
		Ficheiro: processos.dat
		Campos:
			char idProcesso[15];
			int idTipoProcesso;
			char dataDeCadastro[20];
			char estadoDoProcesso[30];
			char descricao[500];
			char acusacao[300];
			char observacao[300];

		-------------------------------------------------
		ENTIDADE: AUDIENCIA
		-------------------------------------------------
		Ficheiro: audiencias.dat
		Campos:
			int id;
			char idProcesso[15];
			char data[11];
			char hora[6];
			char sala[30];
			char juiz[100];
			char resultado[200];
			char dataDefesa[11];   
			
		-------------------------------------------------
		ENTIDADE: USUARIO
		-------------------------------------------------
		Ficheiro: usuarios.dat
		Campos:
			char username[20];
			char password[20];
			int nivelAcesso;
				
			
4. Ficheiros de Dados
		pessoas.dat
		tipos_processo.dat
		processos.dat
		audiencias.dat
		usuarios.dat

5. Implementacao
Linguagem C, no IDE: Dev-C++
*/
