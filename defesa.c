#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include "defesa.h"
#include "audiencia.h"

#define FILENAME "audiencias.dat"

void imprimirLinhaDefesa() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoDefesa(const char *titulo) {
    system("cls");
    imprimirLinhaDefesa();
    printf("     %s\n", titulo);
    imprimirLinhaDefesa();
    printf("\n");
}

void menuDefesa(const char *username) {
    int escolha;

    do {
        cabecalhoDefesa("MENU DEFESA - EXAME");
        
        printf("     Usuario: %s\n\n", username);
        printf("     1. Listar Defesa \n");
        printf("     2. Estatisticas de Defesa\n");
        printf("     3. Sobre\n");
        printf("     4. Voltar\n");
        printf("     0. Sair\n");
        
        imprimirLinhaDefesa();
        printf("\nEscolha: ");

        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                listarDefesa(username);
                break;
            case 2:
                estatisticasDefesa(username);
                break;
            case 3:
                sobreDefesa(username);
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

void listarDefesa(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoDefesa("LISTAR DEFESA");
    printf("Registos com data de defesa DIFERENTE da data informada.\n\n");

    if (!file) {
        printf("Nenhuma audiencia marcada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    char dataComparar[11];
    do {
        printf("Digite a data para comparacao (DD/MM/AAAA): ");
        fgets(dataComparar, sizeof(dataComparar), stdin);
        dataComparar[strcspn(dataComparar, "\n")] = '\0';
        
        if (!validarDataDefesa(dataComparar)) {
            printf("Data invalida! Use o formato DD/MM/AAAA (ex: 15/02/2024)\n");
        }
    } while (!validarDataDefesa(dataComparar));

    Audiencia audiencia;
    int encontrados = 0;
    int totalLidos = 0;

    printf("\n=== AUDIENCIAS COM DATA DE DEFESA DIFERENTE DE %s ===\n", dataComparar);

    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        totalLidos++;
        
        if (strlen(audiencia.dataDefesa) == 10 && 
            validarDataDefesa(audiencia.dataDefesa) && 
            strcmp(audiencia.dataDefesa, dataComparar) != 0) {
            
            encontrados++;
            const char* diaSemana = obterDiaSemana(audiencia.data);
            
            printf("\n--------------------------------------------\n");
            printf("     AUDIENCIA %d\n", encontrados);
            printf("--------------------------------------------\n");
            printf("  ID: %d\n", audiencia.id);
            printf("  Processo: %s\n", audiencia.idProcesso);
            printf("  Data Audiencia: %s (%s)\n", audiencia.data, diaSemana);
            printf("  Hora: %s\n", audiencia.hora);
            printf("  Sala: %s\n", audiencia.sala);
            printf("  Juiz: %s\n", audiencia.juiz);
            printf("  Resultado: %s\n", audiencia.resultado);
            printf("  Data de Defesa: %s\n", audiencia.dataDefesa);
            printf("--------------------------------------------\n");
            
            if (encontrados % 2 == 0) {
                printf("\nPressione qualquer tecla para continuar...");
                getch();
                cabecalhoDefesa("LISTAR DEFESA (continuacao)");
                printf("Comparando com: %s\n\n", dataComparar);
            }
        }
    }

    fclose(file);

    printf("\n");
    printf("============================================\n");
    if (encontrados == 0) {
        printf("NENHUMA AUDIENCIA ENCONTRADA!\n");
        printf("Motivos possiveis:\n");
        printf("  - Data de defesa nao foi preenchida\n");
        printf("  - Todas as defesas estao em %s\n", dataComparar);
        printf("  - Data de defesa invalida\n");
    } else {
        printf("TOTAL ENCONTRADO: %d AUDIENCIA(S)\n", encontrados);
        printf("Total de registos lidos: %d\n", totalLidos);
        printf("Data de comparacao: %s\n", dataComparar);
    }
    printf("============================================\n");

    printf("\nOperacao realizada por: %s", username);
    printf("\n\nPressione qualquer tecla para voltar...");
    getch();
}

void estatisticasDefesa(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    int total = 0;
    int totalComDataValida = 0;
    int defesa2024 = 0, defesa2025 = 0, defesa2026 = 0, defesaOutros = 0;
    Audiencia a;
    int ano;
    int i;
    
    cabecalhoDefesa("ESTATISTICAS DE DEFESA");

    if (!file) {
        printf("Nenhuma audiencia cadastrada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    while (fread(&a, sizeof(Audiencia), 1, file)) {
        total++;
        
        if (strlen(a.dataDefesa) == 10 && validarDataDefesa(a.dataDefesa)) {
            totalComDataValida++;
            
            sscanf(a.dataDefesa, "%*d/%*d/%d", &ano);
            
            switch(ano) {
                case 2024: defesa2024++; break;
                case 2025: defesa2025++; break;
                case 2026: defesa2026++; break;
                default: defesaOutros++; break;
            }
        }
    }
    fclose(file);

    printf("\n");
    printf("========================================\n");
    printf("     RELATORIO ESTATISTICO DE DEFESAS\n");
    printf("========================================\n\n");
    
    printf("Total de audiencias: %d\n", total);
    printf("Com data de defesa valida: %d\n", totalComDataValida);
    printf("Sem data ou data invalida: %d\n\n", total - totalComDataValida);
    
    printf("DISTRIBUICAO POR ANO:\n");
    printf("------------------------\n");
    printf("2024: %d defesa(s)\n", defesa2024);
    printf("2025: %d defesa(s)\n", defesa2025);
    printf("2026: %d defesa(s)\n", defesa2026);
    printf("Outros: %d defesa(s)\n\n", defesaOutros);
    
    if (totalComDataValida > 0) {
        printf("PERCENTUAIS:\n");
        printf("------------------------\n");
        printf("2024: %.1f%%\n", (defesa2024 * 100.0) / totalComDataValida);
        printf("2025: %.1f%%\n", (defesa2025 * 100.0) / totalComDataValida);
        printf("2026: %.1f%%\n", (defesa2026 * 100.0) / totalComDataValida);
        printf("Outros: %.1f%%\n\n", (defesaOutros * 100.0) / totalComDataValida);
        
        printf("GRAFICO:\n");
        printf("------------------------\n");
        
        printf("2024: ");
        for (i = 0; i < defesa2024; i++) printf("*");
        printf(" %d\n", defesa2024);
        
        printf("2025: ");
        for (i = 0; i < defesa2025; i++) printf("*");
        printf(" %d\n", defesa2025);
        
        printf("2026: ");
        for (i = 0; i < defesa2026; i++) printf("*");
        printf(" %d\n", defesa2026);
        
        printf("Outros: ");
        for (i = 0; i < defesaOutros; i++) printf("*");
        printf(" %d\n", defesaOutros);
    } else {
        printf("Nenhuma data de defesa valida encontrada!\n");
        printf("Certifique-se de preencher a Data de Defesa\n");
        printf("ao marcar audiencias.\n");
    }

    printf("\n========================================\n");
    printf("\nPressione qualquer tecla para voltar...");
    getch();
}

void sobreDefesa(const char *username) {
    cabecalhoDefesa("SOBRE O MODULO DEFESA");
    
    printf("\n");
    printf("========================================\n");
    printf("     SISTEMA DE GESTAO TRIBUNAL\n");
    printf("     MODULO: DEFESA / EXAME\n");
    printf("========================================\n\n");
    
    printf("FINALIDADE:\n");
    printf("  Este modulo foi desenvolvido para a Prova\n");
    printf("  de Exame de Fundamentos de Programacao I.\n\n");
    
    printf("FUNCIONALIDADES IMPLEMENTADAS:\n");
    printf("  [1] Listar Defesa - Data DIFERENTE\n");
    printf("  [2] Estatisticas de Defesa\n");
    printf("  [3] Sobre\n\n");
    
    printf("DESENVOLVEDOR:\n");
    printf("  Nome: Ivandro Miguel\n");
    printf("  ID: 34296\n");
    printf("  Turma: C\n");
    printf("  Professor: Eng. Osvaldo Ramos\n\n");
    
    printf("UNIVERSIDADE CATOLICA DE ANGOLA\n");
    printf("Faculdade de Engenharia\n");
    printf("Projeto Final de Programacao\n");
    printf("Data: 12/02/2026\n");
    
    printf("\n========================================\n");
    printf("\nPressione qualquer tecla para voltar...");
    getch();
}
