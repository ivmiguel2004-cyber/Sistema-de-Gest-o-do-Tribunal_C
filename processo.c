#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <conio.h>
#include "processo.h"

#define FILENAME "processos.dat"

void imprimirLinhaPr() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoProcesso(const char *titulo) {
    system("cls");
    imprimirLinhaPr();
    printf("     %s\n", titulo);
    imprimirLinhaPr();
    printf("\n");
}

void obterDataAtual(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, 20, "%d/%m/%Y %H:%M", tm_info);
}

char* gerarCodigoProcesso() {
    static char codigo[15];
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    
    snprintf(codigo, sizeof(codigo), "PROC%02d%02d%02d",
             tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_sec);
    
    return codigo;
}

void menuProcesso(const char *username) {
    int escolha;

    do {
        cabecalhoProcesso("GESTAO DE PROCESSOS");
        
        printf("     1. Cadastrar Processo\n");
        printf("     2. Pesquisar por ID\n");
        printf("     3. Listar Todos\n");
        printf("     4. Voltar\n");
        printf("     0. Sair\n");
        printf("\n     Usuario: %s\n", username);
        imprimirLinhaPr();
        printf("\nEscolha: ");

        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                cadastrarProcesso(username);
                break;
            case 2:
                pesquisarProcessoPorId(username);
                break;
            case 3:
                listarTodosProcessos(username);
                break;
            case 4:
                return;
            case 0:
                printf("\nAplicacao encerrada!\n");
                exit(0);
            default:
                printf("\nOpcao invalida!\n");
                printf("Pressione qualquer tecla...");
                getch();
                break;
        }
    } while (1);
}

void cadastrarProcesso(const char *username) {
    FILE *file = fopen(FILENAME, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo.\n");
        printf("Pressione qualquer tecla...");
        getch();
        return;
    }

    Processo processo;
    
    strcpy(processo.idProcesso, gerarCodigoProcesso());
    obterDataAtual(processo.dataDeCadastro);

    cabecalhoProcesso("CADASTRAR PROCESSO");

    printf("ID do Processo: %s\n", processo.idProcesso);
    printf("Data: %s\n\n", processo.dataDeCadastro);

    printf("Tipo de processo:\n");
    printf("1-Civil 2-Criminal 3-Familiar\n");
    printf("4-Comercial 5-Outro\n");
    printf("Opcao: ");
    scanf("%d", &processo.idTipoProcesso);
    getchar();

    printf("Descricao: ");
    fgets(processo.descricao, sizeof(processo.descricao), stdin);
    processo.descricao[strcspn(processo.descricao, "\n")] = '\0';

    printf("Acusacao: ");
    fgets(processo.acusacao, sizeof(processo.acusacao), stdin);
    processo.acusacao[strcspn(processo.acusacao, "\n")] = '\0';

    printf("Observacoes: ");
    fgets(processo.observacao, sizeof(processo.observacao), stdin);
    processo.observacao[strcspn(processo.observacao, "\n")] = '\0';

    printf("\nEstado do processo:\n");
    printf("1-Em Andamento 2-Pendente\n");
    printf("3-Arquivado 4-Concluido\n");
    printf("Opcao: ");
    int estado;
    scanf("%d", &estado);
    getchar();
    
    switch(estado) {
        case 1: strcpy(processo.estadoDoProcesso, "Em Andamento"); break;
        case 2: strcpy(processo.estadoDoProcesso, "Pendente"); break;
        case 3: strcpy(processo.estadoDoProcesso, "Arquivado"); break;
        case 4: strcpy(processo.estadoDoProcesso, "Concluido"); break;
        default: strcpy(processo.estadoDoProcesso, "Em Andamento");
    }

    fwrite(&processo, sizeof(Processo), 1, file);
    fclose(file);

    printf("\n=== PROCESSO CADASTRADO ===\n");
    printf("ID: %s\n", processo.idProcesso);
    printf("Estado: %s\n", processo.estadoDoProcesso);

    printf("\nPressione qualquer tecla...");
    getch();
}

void pesquisarProcessoPorId(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoProcesso("PESQUISAR PROCESSO");

    if (!file) {
        printf("Nenhum processo cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    char idBusca[15];
    printf("Digite o ID do processo: ");
    fgets(idBusca, sizeof(idBusca), stdin);
    idBusca[strcspn(idBusca, "\n")] = '\0';

    Processo processo;
    int encontrado = 0;

    while (fread(&processo, sizeof(Processo), 1, file)) {
        if (strcmp(processo.idProcesso, idBusca) == 0) {
            encontrado = 1;
            
            printf("\n=== PROCESSO ENCONTRADO ===\n");
            printf("ID: %s\n", processo.idProcesso);
            printf("Data: %s\n", processo.dataDeCadastro);
            printf("Estado: %s\n", processo.estadoDoProcesso);
            printf("Tipo: %d\n", processo.idTipoProcesso);
            printf("\nDescricao: %s\n", processo.descricao);
            printf("\nAcusacao: %s\n", processo.acusacao);
            break;
        }
    }

    fclose(file);

    if (!encontrado) {
        printf("\nProcesso %s nao encontrado.\n", idBusca);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void listarTodosProcessos(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoProcesso("LISTA DE PROCESSOS");

    if (!file) {
        printf("Nenhum processo cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    Processo processo;
    int contador = 0;

    while (fread(&processo, sizeof(Processo), 1, file)) {
        contador++;
        printf("\n=== PROCESSO %d ===\n", contador);
        printf("ID: %s\n", processo.idProcesso);
        printf("Data: %s\n", processo.dataDeCadastro);
        printf("Estado: %s\n", processo.estadoDoProcesso);
        printf("Tipo: %d\n", processo.idTipoProcesso);
        
        if (strlen(processo.descricao) > 50) {
            printf("Descricao: %.50s...\n", processo.descricao);
        } else {
            printf("Descricao: %s\n", processo.descricao);
        }
        
        printf("--------------------\n");
        
        if (contador % 5 == 0) {
            printf("\nPressione qualquer tecla para continuar...");
            getch();
            cabecalhoProcesso("LISTA DE PROCESSOS");
        }
    }

    fclose(file);

    if (contador == 0) {
        printf("Nenhum processo cadastrado.\n");
    } else {
        printf("\nTotal: %d processos\n", contador);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}
