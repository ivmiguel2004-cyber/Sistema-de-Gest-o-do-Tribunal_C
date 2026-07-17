#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>
#include <time.h>
#include "audiencia.h"

#define FILENAME "audiencias.dat"
#define LOGFILE "audiencias_log.txt"

void imprimirLinhaA() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoAudiencia(const char *titulo) {
    system("cls");
    imprimirLinhaA();
    printf("     %s\n", titulo);
    imprimirLinhaA();
    printf("\n");
}

int generateIdA() {
    FILE *file = fopen(FILENAME, "rb");
    int maxId = 0;
    Audiencia audiencia;
    
    if (file) {
        while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
            if (audiencia.id > maxId) maxId = audiencia.id;
        }
        fclose(file);
    }
    return maxId + 1;
}

int validarHora(const char *hora) {
    int h, m;
    if (strlen(hora) != 5) return 0;
    if (hora[2] != ':') return 0;
    if (sscanf(hora, "%d:%d", &h, &m) != 2) return 0;
    if (h < 0 || h > 23) return 0;
    if (m < 0 || m > 59) return 0;
    return 1;
}

int validarDataAudiencia(const char *data) {
    int dia, mes, ano;
    if (strlen(data) != 10) return 0;
    if (data[2] != '/' || data[5] != '/') return 0;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) return 0;
    if (dia < 1 || dia > 31) return 0;
    if (mes < 1 || mes > 12) return 0;
    if (ano < 2020 || ano > 2100) return 0;
    
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0)) {
        diasPorMes[1] = 29;
    }
    if (dia > diasPorMes[mes-1]) return 0;
    return 1;
}

int validarDataDefesa(const char *data) {
    int dia, mes, ano;
    if (strlen(data) != 10) return 0;
    if (data[2] != '/' || data[5] != '/') return 0;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) return 0;
    if (dia < 1 || dia > 31) return 0;
    if (mes < 1 || mes > 12) return 0;
    if (ano < 2020 || ano > 2100) return 0;
    
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0)) {
        diasPorMes[1] = 29;
    }
    if (dia > diasPorMes[mes-1]) return 0;
    return 1;
}

void registrarLogAudiencia(const char *username, const char *acao, int idAudiencia) {
    FILE *log = fopen(LOGFILE, "a");
    if (log) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        char dataHora[20];
        strftime(dataHora, 20, "%d/%m/%Y %H:%M:%S", tm_info);
        fprintf(log, "[%s] Usuario: %s | Acao: %s | Audiencia ID: %d\n",
                dataHora, username, acao, idAudiencia);
        fclose(log);
    }
}

int verificarConflitoHorario(const char *data, const char *hora, const char *sala) {
    FILE *file = fopen(FILENAME, "rb");
    if (!file) return 0;
    Audiencia audiencia;
    int conflito = 0;
    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        if (strcmp(audiencia.data, data) == 0 &&
            strcmp(audiencia.hora, hora) == 0 &&
            strcmp(audiencia.sala, sala) == 0) {
            conflito = 1;
            break;
        }
    }
    fclose(file);
    return conflito;
}

const char* obterDiaSemana(const char *data) {
    int dia, mes, ano;
    sscanf(data, "%d/%d/%d", &dia, &mes, &ano);
    if (mes < 3) {
        mes += 12;
        ano--;
    }
    int k = ano % 100;
    int j = ano / 100;
    int h = (dia + (13*(mes+1))/5 + k + k/4 + j/4 + 5*j) % 7;
    const char* dias[] = {"Sabado", "Domingo", "Segunda", "Terca", 
                         "Quarta", "Quinta", "Sexta"};
    return dias[h];
}

void menuAudiencia(const char *username) {
    int escolha;

    do {
        cabecalhoAudiencia("GESTAO DE AUDIENCIAS");
        
        printf("     1. Marcar Audiencia\n");
        printf("     2. Listar Audiencias\n");
        printf("     3. Pesquisar Audiencias\n");
        printf("     4. Audiencias Hoje\n");
        printf("     5. Relatorio Mensal\n");
        printf("     6. Voltar\n");
        printf("     0. Sair\n");
        printf("\n     Usuario: %s\n", username);
        imprimirLinhaA();
        printf("\nEscolha: ");

        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                marcarAudiencia(username);
                break;
            case 2:
                listarAudiencias(username);
                break;
            case 3:
                pesquisarAudiencias(username);
                break;
            case 4:
                listarAudienciasHoje(username);
                break;
            case 5:
                gerarRelatorioMensal(username);
                break;
            case 6:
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

void marcarAudiencia(const char *username) {
    FILE *file = fopen(FILENAME, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo.\n");
        printf("Pressione qualquer tecla...");
        getch();
        return;
    }

    Audiencia audiencia;
    audiencia.id = generateIdA();

    cabecalhoAudiencia("MARCAR AUDIENCIA");

    printf("ID da Audiencia: %d\n\n", audiencia.id);
    
    printf("ID do Processo: ");
    fgets(audiencia.idProcesso, sizeof(audiencia.idProcesso), stdin);
    audiencia.idProcesso[strcspn(audiencia.idProcesso, "\n")] = '\0';

    do {
        printf("Data da Audiencia (DD/MM/AAAA): ");
        fgets(audiencia.data, sizeof(audiencia.data), stdin);
        audiencia.data[strcspn(audiencia.data, "\n")] = '\0';
        if (!validarDataAudiencia(audiencia.data)) {
            printf("Data invalida! Use o formato DD/MM/AAAA (ex: 15/02/2024)\n");
        }
    } while (!validarDataAudiencia(audiencia.data));

    do {
        printf("Hora da Audiencia (HH:MM): ");
        fgets(audiencia.hora, sizeof(audiencia.hora), stdin);
        audiencia.hora[strcspn(audiencia.hora, "\n")] = '\0';
        if (!validarHora(audiencia.hora)) {
            printf("Hora invalida! Use o formato HH:MM (ex: 14:30)\n");
        }
    } while (!validarHora(audiencia.hora));

    do {
        printf("Sala: ");
        fgets(audiencia.sala, sizeof(audiencia.sala), stdin);
        audiencia.sala[strcspn(audiencia.sala, "\n")] = '\0';
        
        if (verificarConflitoHorario(audiencia.data, audiencia.hora, audiencia.sala)) {
            printf("ATENCAO: Esta sala ja esta reservada para esta data e hora!\n");
            printf("Deseja continuar mesmo assim? (s/n): ");
            char resposta = getchar();
            getchar();
            if (resposta == 'n' || resposta == 'N') {
                continue;
            }
        }
    } while (strlen(audiencia.sala) == 0);

    printf("Nome do Juiz: ");
    fgets(audiencia.juiz, sizeof(audiencia.juiz), stdin);
    audiencia.juiz[strcspn(audiencia.juiz, "\n")] = '\0';

    printf("Resultado previsto: ");
    fgets(audiencia.resultado, sizeof(audiencia.resultado), stdin);
    audiencia.resultado[strcspn(audiencia.resultado, "\n")] = '\0';

    do {
        printf("Data de Defesa (DD/MM/AAAA): ");
        fgets(audiencia.dataDefesa, sizeof(audiencia.dataDefesa), stdin);
        audiencia.dataDefesa[strcspn(audiencia.dataDefesa, "\n")] = '\0';
        if (!validarDataDefesa(audiencia.dataDefesa)) {
            printf("Data invalida! Use o formato DD/MM/AAAA (ex: 15/02/2024)\n");
        }
    } while (!validarDataDefesa(audiencia.dataDefesa));

    const char* diaSemana = obterDiaSemana(audiencia.data);

    fwrite(&audiencia, sizeof(Audiencia), 1, file);
    fclose(file);

    registrarLogAudiencia(username, "Marcou audiencia", audiencia.id);

    printf("\n--------------------------------------------\n");
    printf("     AUDIENCIA MARCADA COM SUCESSO!\n");
    printf("--------------------------------------------\n");
    printf("\nDetalhes:\n");
    printf("  ID: %d\n", audiencia.id);
    printf("  Processo: %s\n", audiencia.idProcesso);
    printf("  Data: %s (%s)\n", audiencia.data, diaSemana);
    printf("  Hora: %s\n", audiencia.hora);
    printf("  Sala: %s\n", audiencia.sala);
    printf("  Juiz: %s\n", audiencia.juiz);
    printf("  Resultado previsto: %s\n", audiencia.resultado);
    printf("  Data de Defesa: %s\n", audiencia.dataDefesa);
    printf("\n--------------------------------------------\n");

    printf("\nPressione qualquer tecla para continuar...");
    getch();
}

void listarAudiencias(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoAudiencia("LISTA DE AUDIENCIAS");

    if (!file) {
        printf("Nenhuma audiencia marcada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    Audiencia audiencia;
    int contador = 0;

    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        contador++;
        const char* diaSemana = obterDiaSemana(audiencia.data);
        
        printf("\n--------------------------------------------\n");
        printf("     AUDIENCIA %d\n", contador);
        printf("--------------------------------------------\n");
        printf("  ID: %d\n", audiencia.id);
        printf("  Processo: %s\n", audiencia.idProcesso);
        printf("  Data: %s (%s)\n", audiencia.data, diaSemana);
        printf("  Hora: %s\n", audiencia.hora);
        printf("  Sala: %s\n", audiencia.sala);
        printf("  Juiz: %s\n", audiencia.juiz);
        printf("  Resultado: %s\n", audiencia.resultado);
        printf("  Data de Defesa: %s\n", audiencia.dataDefesa);
        printf("--------------------------------------------\n");
        
        if (contador % 2 == 0) {
            printf("\nPressione qualquer tecla para proxima pagina...");
            getch();
            cabecalhoAudiencia("LISTA DE AUDIENCIAS (continuacao)");
        }
    }

    fclose(file);

    if (contador == 0) {
        printf("\nNenhuma audiencia marcada.\n");
    } else {
        printf("\n--------------------------------------------\n");
        printf("     Total: %d audiencia(s)\n", contador);
        printf("--------------------------------------------\n");
    }

    printf("\nPressione qualquer tecla para voltar...");
    getch();
}

void pesquisarAudiencias(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoAudiencia("PESQUISAR AUDIENCIAS");

    if (!file) {
        printf("Nenhuma audiencia marcada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    char filtroData[11] = "";
    char filtroJuiz[100] = "";
    char filtroSala[30] = "";
    
    printf("=== FILTROS DE PESQUISA ===\n\n");
    
    printf("Data (DD/MM/AAAA, enter para ignorar): ");
    fgets(filtroData, sizeof(filtroData), stdin);
    filtroData[strcspn(filtroData, "\n")] = '\0';
    
    printf("Juiz (ou parte, enter para ignorar): ");
    fgets(filtroJuiz, sizeof(filtroJuiz), stdin);
    filtroJuiz[strcspn(filtroJuiz, "\n")] = '\0';
    
    printf("Sala (ou parte, enter para ignorar): ");
    fgets(filtroSala, sizeof(filtroSala), stdin);
    filtroSala[strcspn(filtroSala, "\n")] = '\0';

    Audiencia audiencia;
    int encontrados = 0;

    printf("\n=== RESULTADOS DA PESQUISA ===\n");
    
    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        int corresponde = 1;
        
        if (strlen(filtroData) > 0) {
            if (strcmp(audiencia.data, filtroData) != 0) corresponde = 0;
        }
        if (corresponde && strlen(filtroJuiz) > 0) {
            if (strstr(audiencia.juiz, filtroJuiz) == NULL) corresponde = 0;
        }
        if (corresponde && strlen(filtroSala) > 0) {
            if (strstr(audiencia.sala, filtroSala) == NULL) corresponde = 0;
        }
        
        if (corresponde) {
            encontrados++;
            const char* diaSemana = obterDiaSemana(audiencia.data);
            
            printf("\n=== AUDIENCIA %d ===\n", encontrados);
            printf("ID: %d\n", audiencia.id);
            printf("Processo: %s\n", audiencia.idProcesso);
            printf("Data: %s (%s)\n", audiencia.data, diaSemana);
            printf("Hora: %s\n", audiencia.hora);
            printf("Sala: %s\n", audiencia.sala);
            printf("Juiz: %s\n", audiencia.juiz);
            printf("Resultado: %s\n", audiencia.resultado);
            printf("Data de Defesa: %s\n", audiencia.dataDefesa);
            printf("--------------------\n");
            
            if (encontrados % 3 == 0) {
                printf("\nPressione qualquer tecla para continuar...");
                getch();
                cabecalhoAudiencia("PESQUISA - RESULTADOS (continuacao)");
            }
        }
    }

    fclose(file);

    if (encontrados == 0) {
        printf("\nNenhuma audiencia encontrada com os filtros especificados.\n");
    } else {
        printf("\n=== TOTAL ENCONTRADO: %d AUDIENCIA(S) ===\n", encontrados);
    }

    printf("\nPressione qualquer tecla para voltar...");
    getch();
}

void listarAudienciasHoje(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoAudiencia("AUDIENCIAS PARA HOJE");

    if (!file) {
        printf("Nenhuma audiencia marcada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char dataHoje[11];
    strftime(dataHoje, 11, "%d/%m/%Y", tm_info);

    Audiencia audiencia;
    int contador = 0;

    printf("Data de hoje: %s\n\n", dataHoje);
    
    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        if (strcmp(audiencia.data, dataHoje) == 0) {
            contador++;
            const char* diaSemana = obterDiaSemana(audiencia.data);
            
            printf("\n=== AUDIENCIA %d ===\n", contador);
            printf("ID: %d\n", audiencia.id);
            printf("Processo: %s\n", audiencia.idProcesso);
            printf("Hora: %s\n", audiencia.hora);
            printf("Sala: %s\n", audiencia.sala);
            printf("Juiz: %s\n", audiencia.juiz);
            printf("Resultado: %s\n", audiencia.resultado);
            printf("Data de Defesa: %s\n", audiencia.dataDefesa);
            printf("--------------------\n");
        }
    }

    fclose(file);

    if (contador == 0) {
        printf("\nNenhuma audiencia marcada para hoje.\n");
    } else {
        printf("\n=== TOTAL PARA HOJE: %d AUDIENCIA(S) ===\n", contador);
    }

    printf("\nPressione qualquer tecla para voltar...");
    getch();
}

void gerarRelatorioMensal(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoAudiencia("RELATORIO MENSAL");

    if (!file) {
        printf("Nenhuma audiencia marcada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    int mes, ano;
    printf("Mes (1-12): ");
    scanf("%d", &mes);
    printf("Ano (ex: 2024): ");
    scanf("%d", &ano);
    getchar();

    if (mes < 1 || mes > 12 || ano < 2020 || ano > 2100) {
        printf("\nData invalida!\n");
        fclose(file);
        printf("Pressione qualquer tecla...");
        getch();
        return;
    }

    Audiencia audiencia;
    int total = 0;
    int porJuiz[10] = {0};
    char juizes[10][100] = {{0}};
    int numJuizes = 0;
    int dia, m, a;
    int i, j;

    while (fread(&audiencia, sizeof(Audiencia), 1, file)) {
        sscanf(audiencia.data, "%d/%d/%d", &dia, &m, &a);
        
        if (m == mes && a == ano) {
            total++;
            
            int encontrado = 0;
            for (i = 0; i < numJuizes; i++) {
                if (strcmp(juizes[i], audiencia.juiz) == 0) {
                    porJuiz[i]++;
                    encontrado = 1;
                    break;
                }
            }
            
            if (!encontrado && numJuizes < 10) {
                strcpy(juizes[numJuizes], audiencia.juiz);
                porJuiz[numJuizes] = 1;
                numJuizes++;
            }
        }
    }

    fclose(file);

    printf("\n=== RELATORIO MENSAL %02d/%d ===\n", mes, ano);
    printf("Total de audiencias: %d\n\n", total);
    
    if (total > 0) {
        printf("Distribuicao por juiz:\n");
        for (i = 0; i < numJuizes; i++) {
            printf("  %s: %d audiencia(s)\n", juizes[i], porJuiz[i]);
        }
        
        printf("\nGrafico de distribuicao:\n");
        for (i = 0; i < numJuizes; i++) {
            printf("%-30s: ", juizes[i]);
            int barras = (porJuiz[i] * 50) / total;
            for (j = 0; j < barras; j++) printf("#");
            printf(" %d\n", porJuiz[i]);
        }
    }

    printf("\nPressione qualquer tecla para voltar...");
    getch();
}
