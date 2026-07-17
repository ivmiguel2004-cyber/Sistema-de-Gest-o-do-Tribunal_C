#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <conio.h>
#include "pessoa.h"

#define FILENAME "pessoas.dat"

void imprimirLinhaP() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoPessoa(const char *titulo) {
    system("cls");
    imprimirLinhaP();
    printf("     %s\n", titulo);
    imprimirLinhaP();
    printf("\n");
}

int validarDataP(const char *data) {
    int dia, mes, ano;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) return 0;
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12) return 0;
    return 1;
}

int validarTelefoneP(const char *telefone) {
    int i;
    if (strlen(telefone) != 9) return 0;
    for (i = 0; i < 9; i++) {
        if (telefone[i] < '0' || telefone[i] > '9') return 0;
    }
    return 1;
}

int generateIdP() {
    FILE *file = fopen(FILENAME, "rb");
    int maxId = 0;
    Pessoa pessoa;
    
    if (file) {
        while (fread(&pessoa, sizeof(Pessoa), 1, file)) {
            if (pessoa.id > maxId) maxId = pessoa.id;
        }
        fclose(file);
    }
    return maxId + 1;
}

const char* obterDescricaoTipoPessoa(int idTipoPessoa) {
    switch (idTipoPessoa) {
        case 1: return "Juiz";
        case 2: return "Advogado";
        case 3: return "Requerente";
        case 4: return "Reu";
        case 5: return "Funcionario";
        default: return "Outro";
    }
}

void menuPessoa(const char *username) {
    int escolha;

    do {
        cabecalhoPessoa("GESTAO DE PESSOAS");
        
        printf("     1. Cadastrar Pessoa\n");
        printf("     2. Pesquisar por ID\n");
        printf("     3. Apagar por ID\n");
        printf("     4. Editar por ID\n");
        printf("     5. Listar Todas\n");
        printf("     6. Voltar\n");
        printf("     0. Sair\n");
        printf("\n     Usuario: %s\n", username);
        imprimirLinhaP();
        printf("\nEscolha: ");

        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                cadastrarPessoa(username);
                break;
            case 2:
                pesquisarPessoaPorId(username);
                break;
            case 3:
                apagarPessoaPorId(username);
                break;
            case 4:
                editarPessoaPorId(username);
                break;
            case 5:
                listarPessoas(username);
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

void cadastrarPessoa(const char *username) {
    FILE *file = fopen(FILENAME, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo.\n");
        printf("Pressione qualquer tecla...");
        getch();
        return;
    }

    Pessoa pessoa;
    pessoa.id = generateIdP();

    cabecalhoPessoa("CADASTRAR PESSOA");

    printf("ID gerado: %d\n\n", pessoa.id);

    int opcaoGenero;
    do {
        printf("Genero (1-Masculino, 2-Feminino): ");
        scanf("%d", &opcaoGenero);
        getchar();
        
        if (opcaoGenero == 1) strcpy(pessoa.genero, "Masculino");
        else if (opcaoGenero == 2) strcpy(pessoa.genero, "Feminino");
        else printf("Opcao invalida!\n");
    } while (opcaoGenero != 1 && opcaoGenero != 2);

    printf("Nome: ");
    fgets(pessoa.nomePessoa, sizeof(pessoa.nomePessoa), stdin);
    pessoa.nomePessoa[strcspn(pessoa.nomePessoa, "\n")] = '\0';

    printf("BI: ");
    fgets(pessoa.biPessoa, sizeof(pessoa.biPessoa), stdin);
    pessoa.biPessoa[strcspn(pessoa.biPessoa, "\n")] = '\0';

    printf("Nacionalidade: ");
    fgets(pessoa.nacionalidade, sizeof(pessoa.nacionalidade), stdin);
    pessoa.nacionalidade[strcspn(pessoa.nacionalidade, "\n")] = '\0';

    do {
        printf("Data nascimento (DD/MM/AAAA): ");
        fgets(pessoa.dataNascimentoPessoa, sizeof(pessoa.dataNascimentoPessoa), stdin);
        pessoa.dataNascimentoPessoa[strcspn(pessoa.dataNascimentoPessoa, "\n")] = '\0';
        
        if (!validarDataP(pessoa.dataNascimentoPessoa)) {
            printf("Data invalida! Use DD/MM/AAAA\n");
        }
    } while (!validarDataP(pessoa.dataNascimentoPessoa));

    do {
        printf("Telefone (9 digitos): ");
        fgets(pessoa.telefonePessoa, sizeof(pessoa.telefonePessoa), stdin);
        pessoa.telefonePessoa[strcspn(pessoa.telefonePessoa, "\n")] = '\0';
        
        if (!validarTelefoneP(pessoa.telefonePessoa)) {
            printf("Telefone invalido! Use 9 digitos\n");
        }
    } while (!validarTelefoneP(pessoa.telefonePessoa));

    printf("\nTipo de pessoa:\n");
    printf("1-Juiz 2-Advogado 3-Requerente\n");
    printf("4-Reu 5-Funcionario 6-Outro\n");
    printf("Opcao: ");
    scanf("%d", &pessoa.idTipoPessoa);
    getchar();
    
    printf("Morada: ");
    fgets(pessoa.morada, sizeof(pessoa.morada), stdin);
    pessoa.morada[strcspn(pessoa.morada, "\n")] = '\0';

    fwrite(&pessoa, sizeof(Pessoa), 1, file);
    fclose(file);

    printf("\n=== PESSOA CADASTRADA COM SUCESSO ===\n");
    printf("ID: %d | Nome: %s\n", pessoa.id, pessoa.nomePessoa);
    
    printf("\nPressione qualquer tecla...");
    getch();
}

void pesquisarPessoaPorId(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoPessoa("PESQUISAR PESSOA");

    if (!file) {
        printf("Nenhuma pessoa cadastrada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    int idProcurado;
    printf("Digite o ID da pessoa: ");
    scanf("%d", &idProcurado);
    getchar();

    Pessoa pessoa;
    int encontrado = 0;

    while (fread(&pessoa, sizeof(Pessoa), 1, file)) {
        if (pessoa.id == idProcurado) {
            encontrado = 1;
            printf("\n=== PESSOA ENCONTRADA ===\n");
            printf("ID: %d\n", pessoa.id);
            printf("Nome: %s\n", pessoa.nomePessoa);
            printf("BI: %s\n", pessoa.biPessoa);
            printf("Genero: %s\n", pessoa.genero);
            printf("Nacionalidade: %s\n", pessoa.nacionalidade);
            printf("Data Nascimento: %s\n", pessoa.dataNascimentoPessoa);
            printf("Telefone: %s\n", pessoa.telefonePessoa);
            printf("Tipo: %s\n", obterDescricaoTipoPessoa(pessoa.idTipoPessoa));
            printf("Morada: %s\n", pessoa.morada);
            break;
        }
    }

    fclose(file);

    if (!encontrado) {
        printf("\nPessoa com ID %d nao encontrada.\n", idProcurado);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void listarPessoas(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoPessoa("LISTA DE PESSOAS");

    if (!file) {
        printf("Nenhuma pessoa cadastrada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    Pessoa pessoa;
    int contador = 0;

    while (fread(&pessoa, sizeof(Pessoa), 1, file)) {
        contador++;
        printf("\n=== PESSOA %d ===\n", contador);
        printf("ID: %d\n", pessoa.id);
        printf("Nome: %s\n", pessoa.nomePessoa);
        printf("BI: %s\n", pessoa.biPessoa);
        printf("Telefone: %s\n", pessoa.telefonePessoa);
        printf("Tipo: %s\n", obterDescricaoTipoPessoa(pessoa.idTipoPessoa));
        printf("-------------------\n");
        
        if (contador % 5 == 0) {
            printf("\nPressione qualquer tecla para continuar...");
            getch();
            cabecalhoPessoa("LISTA DE PESSOAS");
        }
    }

    fclose(file);

    if (contador == 0) {
        printf("Nenhuma pessoa cadastrada.\n");
    } else {
        printf("\nTotal: %d pessoas\n", contador);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void apagarPessoaPorId(const char *username) {
    FILE *file = fopen(FILENAME, "rb");
    
    cabecalhoPessoa("APAGAR PESSOA");

    if (!file) {
        printf("Nenhuma pessoa cadastrada.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }

    int idApagar;
    printf("Digite o ID da pessoa a apagar: ");
    scanf("%d", &idApagar);
    getchar();

    FILE *tempFile = fopen("temp.dat", "wb");
    Pessoa pessoa;
    int encontrado = 0;
    char confirmacao;

    rewind(file);
    while (fread(&pessoa, sizeof(Pessoa), 1, file)) {
        if (pessoa.id == idApagar) {
            encontrado = 1;
            printf("\nPESSOA ENCONTRADA:\n");
            printf("ID: %d | Nome: %s\n", pessoa.id, pessoa.nomePessoa);
            
            printf("\nApagar esta pessoa? (s/n): ");
            scanf(" %c", &confirmacao);
            getchar();
            
            if (confirmacao == 's' || confirmacao == 'S') {
                printf("Pessoa apagada com sucesso!\n");
            } else {
                printf("Operacao cancelada.\n");
                fwrite(&pessoa, sizeof(Pessoa), 1, tempFile);
            }
        } else {
            fwrite(&pessoa, sizeof(Pessoa), 1, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (encontrado) {
        remove(FILENAME);
        rename("temp.dat", FILENAME);
    } else {
        remove("temp.dat");
        printf("\nPessoa com ID %d nao encontrada.\n", idApagar);
    }

    printf("\nPressione qualquer tecla...");
    getch();
}

void editarPessoaPorId(const char *username) {
    cabecalhoPessoa("EDITAR PESSOA");
    
    printf("Funcionalidade em desenvolvimento...\n");
    printf("Pressione qualquer tecla...");
    getch();
}
