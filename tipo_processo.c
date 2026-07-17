#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <conio.h>
#include "tipo_processo.h"

#define FILENAME "tipos_processo.dat"

void imprimirLinhaT() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoTipo(const char *titulo) {
    system("cls");
    imprimirLinhaT();
    printf("     %s\n", titulo);
    imprimirLinhaT();
    printf("\n");
}

int generateIdT() {
    FILE *file = fopen(FILENAME, "rb");
    int maxId = 0;
    TipoProcesso tipo;
    
    if (file) {
        while (fread(&tipo, sizeof(TipoProcesso), 1, file)) {
            if (tipo.id > maxId) maxId = tipo.id;
        }
        fclose(file);
    }
    return maxId + 1;
}

void menuTipoProcesso(const char *username) {
    int escolha;

    do {
        cabecalhoTipo("TIPOS DE PROCESSOS");
        
        printf("     1. Cadastrar Tipo\n");
        printf("     2. Listar Tipos\n");
        printf("     3. Pesquisar Tipo\n");
        printf("     4. Estatisticas\n");
        printf("     5. Voltar\n");
        printf("     0. Sair\n");
        printf("\n     Usuario: %s\n", username);
        imprimirLinhaT();
        printf("\nEscolha: ");

        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                cadastrarTipoProcesso(username);
                break;
            case 2:
                listarTiposProcesso(username);
                break;
            case 3:
                pesquisarTipoProcesso(username);
                break;
            case 4:
                mostrarEstatisticasTipos(username);
                break;
            case 5:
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

void cadastrarTipoProcesso(const char *username) {
    FILE *file = fopen(FILENAME, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo.\n");
        printf("Pressione qualquer tecla...");
        getch();
        return;
    }

    TipoProcesso tipo;
    tipo.id = generateIdT();

    cabecalhoTipo("CADASTRAR TIPO");

    printf("ID: %d\n", tipo.id);
    
    printf("Nome do Tipo: ");
    fgets(tipo.nome, sizeof(tipo.nome), stdin);
    tipo.nome[strcspn(tipo.nome, "\n")] = '\0';

    printf("Descricao: ");
    fgets(tipo.descricao, sizeof(tipo.descricao), stdin);
    tipo.descricao[strcspn(tipo.descricao, "\n")] = '\0';

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char dataCriacao[20];
    strftime(dataCriacao, 20, "%d/%m/%Y %H:%M", tm_info);
    
    fwrite(&tipo, sizeof(TipoProcesso), 1, file);
    fclose(file);

    printf("\n=== TIPO CADASTRADO ===\n");
    printf("ID: %d | Nome: %s\n", tipo.id, tipo.nome);
    printf("Data de criacao: %s\n", dataCriacao);

    printf("\nPressione qualquer tecla...");
    getch();
}

void listarTiposProcesso(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoTipo("LISTA DE TIPOS");

    if (!file) {
        printf("Nenhum tipo cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    TipoProcesso tipo;
    int contador = 0;

    while (fread(&tipo, sizeof(TipoProcesso), 1, file)) {
        contador++;
        printf("\n=== TIPO %d ===\n", contador);
        printf("ID: %d\n", tipo.id);
        printf("Nome: %s\n", tipo.nome);
        printf("Descricao: %s\n", tipo.descricao);
        printf("--------------------\n");
        
        if (contador % 5 == 0) {
            printf("\nPressione qualquer tecla para continuar...");
            getch();
            cabecalhoTipo("LISTA DE TIPOS (continuacao)");
        }
    }

    fclose(file);

    if (contador == 0) {
        printf("Nenhum tipo cadastrado.\n");
    } else {
        printf("\nTotal: %d tipos\n", contador);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void pesquisarTipoProcesso(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoTipo("PESQUISAR TIPO");

    if (!file) {
        printf("Nenhum tipo cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    char termo[100];
    printf("Digite o termo de pesquisa (nome ou descricao): ");
    fgets(termo, sizeof(termo), stdin);
    termo[strcspn(termo, "\n")] = '\0';

    TipoProcesso tipo;
    int encontrados = 0;

    while (fread(&tipo, sizeof(TipoProcesso), 1, file)) {
        if (strstr(tipo.nome, termo) != NULL || strstr(tipo.descricao, termo) != NULL) {
            encontrados++;
            printf("\n=== TIPO ENCONTRADO %d ===\n", encontrados);
            printf("ID: %d\n", tipo.id);
            printf("Nome: %s\n", tipo.nome);
            printf("Descricao: %s\n", tipo.descricao);
            printf("--------------------\n");
        }
    }

    fclose(file);

    if (encontrados == 0) {
        printf("\nNenhum tipo encontrado com o termo: %s\n", termo);
    } else {
        printf("\nTotal encontrado: %d tipos\n", encontrados);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void mostrarEstatisticasTipos(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoTipo("ESTATISTICAS DE TIPOS");

    if (!file) {
        printf("Nenhum tipo cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    TipoProcesso tipo;
    int total = 0;
    int maiorId = 0;
    char tipoMaisLongo[100] = "";

    fseek(file, 0, SEEK_END);
    long tamanhoArquivo = ftell(file);
    rewind(file);

    while (fread(&tipo, sizeof(TipoProcesso), 1, file)) {
        total++;
        if (tipo.id > maiorId) maiorId = tipo.id;
        if (strlen(tipo.nome) > strlen(tipoMaisLongo)) {
            strcpy(tipoMaisLongo, tipo.nome);
        }
    }

    fclose(file);

    printf("=== ESTATISTICAS ===\n");
    printf("Total de tipos cadastrados: %d\n", total);
    printf("Ultimo ID gerado: %d\n", maiorId);
    printf("Tamanho do arquivo: %ld bytes\n", tamanhoArquivo);
    printf("Tamanho medio por registro: %.2f bytes\n", 
           total > 0 ? (float)tamanhoArquivo / total : 0);
    printf("Nome mais longo: %s (%d caracteres)\n", 
           tipoMaisLongo, (int)strlen(tipoMaisLongo));
    
    printf("\n=== DISTRIBUICAO POR TAMANHO ===\n");
    printf("Cada '*' representa 1 tipo\n");
    int i;
    for (i = 0; i < total; i++) {
        printf("*");
        if ((i + 1) % 20 == 0) printf("\n");
    }
    if (total % 20 != 0) printf("\n");

    printf("\nPressione qualquer tecla...");
    getch();
}
