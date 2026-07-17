#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "pessoa.h"
#include "processo.h"
#include "tipo_processo.h"
#include "audiencia.h"
#include "defesa.h"
#include "login.h"

void exibirMenuTribunal(const char *username, int nivelAcesso);
void exibirMenuTribunalComarca(const char *username, int nivelAcesso);

int nivelMenu = 0;

void imprimirLinhaAsteriscos() {
    int i;
    for (i = 0; i < 94; i++) {
        printf("*");
    }
    printf("\n");
}

void centralizarTextoComBordas(const char *texto) {
    int comprimento;
    int espacos;
    int i;
    
    comprimento = strlen(texto);
    espacos = (94 - 4 - comprimento) / 2;
    
    printf("**");
    for (i = 0; i < espacos; i++) {
        printf(" ");
    }
    printf("%s", texto);
    for (i = 0; i < espacos; i++) {
        printf(" ");
    }
    
    if ((comprimento % 2) != ((94 - 4) % 2)) {
        printf(" ");
    }
    printf("**\n");
}

void imprimirItemMenuEsquerda(const char *texto) {
    int comprimento;
    int espacosDireita;
    int i;
    
    comprimento = strlen(texto);
    espacosDireita = 94 - 4 - 3 - comprimento;
    
    printf("**");
    for (i = 0; i < 3; i++) {
        printf(" ");
    }
    printf("%s", texto);
    for (i = 0; i < espacosDireita; i++) {
        printf(" ");
    }
    printf("**\n");
}

void exibirMenuPrincipal() {
    int escolha;
    int flag = 0;

    nivelMenu = 0;
    
    do {
        system("cls");
        
        imprimirLinhaAsteriscos();
        centralizarTextoComBordas("SISTEMA DE GESTAO DO TRIBUNAL");
        centralizarTextoComBordas("SGT");
        centralizarTextoComBordas("");
        centralizarTextoComBordas("UNIVERSIDADE CATOLICA DE ANGOLA");
        centralizarTextoComBordas("PROJECTO FINAL DE PROGRAMACAO");
        centralizarTextoComBordas("");
        centralizarTextoComBordas("");
        
        imprimirItemMenuEsquerda("[1]  ENTRAR NO SISTEMA");
        imprimirItemMenuEsquerda("[0]  SAIR");
        
        centralizarTextoComBordas("");
        centralizarTextoComBordas("------------------------------------------------------------------------------------");
        centralizarTextoComBordas("PROGRAMADOR: IVANDRO_MIGUEL  ID: 34296  SALA:   TURMA_C  PROFESSOR: ENG_RAMOS");
        imprimirLinhaAsteriscos();
        
        printf("\n");
        
        if (flag) {
            printf("** OPCAO INVALIDA  INSIRA 1 OU 0 VALIDO PARA CONTINUAR                                  **\n");
        } else {
            printf("** DIGITE SUA ESCOLHA                                                                      **\n");
        }
        
        printf("**                                                                                            **\n");
        printf("** ");

        if (scanf("%d", &escolha) != 1) {
            printf("** ENTRADA INVALIDA  INSIRA UM NUMERO VALIDO                                                 **\n");
            while (getchar() != '\n');
            flag = 1;
            continue;
        }
        getchar();

        if (escolha == 1) {
            menuLogin();
            return;
        } else if (escolha == 0) {
            system("cls");
            imprimirLinhaAsteriscos();
            centralizarTextoComBordas("APLICACAO ENCERRADA");
            centralizarTextoComBordas("OBRIGADO");
            imprimirLinhaAsteriscos();
            printf("\n** PRESSIONE QUALQUER TECLA PARA SAIR                                                      **\n");
            getch();
            exit(0);
        } else {
            flag = 1;
        }
    } while (1);
}

void exibirMenuPrincipalComUsuario(const char *username, int nivelAcesso) {
    system("cls");
    nivelMenu = 1;
    exibirMenuTribunal(username, nivelAcesso);
}

void exibirMenuTribunal(const char *username, int nivelAcesso) {
    int escolha;
    int flag = 0;

    do {
        system("cls");
        
        imprimirLinhaAsteriscos();
        centralizarTextoComBordas("QUAL TRIBUNAL DESEJA ACEDER");
        centralizarTextoComBordas("");
        
        imprimirItemMenuEsquerda("[1]  TRIBUNAL SUPREMO");
        imprimirItemMenuEsquerda("[2]  TRIBUNAL DA RELACAO");
        imprimirItemMenuEsquerda("[3]  TRIBUNAL DE COMARCA");
        imprimirItemMenuEsquerda("[0]  VOLTAR AO LOGIN");
        
        centralizarTextoComBordas("");
        centralizarTextoComBordas("------------------------------------------------------------------------------------");
        printf("** Usuario: %-75s **\n", username);
        centralizarTextoComBordas("PROGRAMADOR: IVANDRO MIGUEL  ID:34296  TURMA: C  PROFESSOR: ENG RAMOS SISTEMA SGT");
        imprimirLinhaAsteriscos();
        
        printf("\n");
        
        if (flag) {
            printf("** OPCAO INVALIDA  INSIRA 0, 1, 2 OU 3 VALIDO PARA CONTINUAR                                **\n");
        } else {
            printf("** DIGITE SUA ESCOLHA                                                                      **\n");
        }
        
        printf("**                                                                                            **\n");
        printf("** ");

        if (scanf("%d", &escolha) != 1) {
            printf("** ENTRADA INVALIDA  INSIRA UM NUMERO VALIDO                                                 **\n");
            while (getchar() != '\n');
            flag = 1;
            continue;
        }
        
        getchar();

        switch (escolha) {
            case 1:
                system("cls");
                imprimirLinhaAsteriscos();
                centralizarTextoComBordas("MODULO TRIBUNAL SUPREMO");
                centralizarTextoComBordas("EM DESENVOLVIMENTO");
                imprimirLinhaAsteriscos();
                printf("\n** PRESSIONE QUALQUER TECLA PARA CONTINUAR                                                **\n");
                getch();
                flag = 0;
                break;
            case 2:
                system("cls");
                imprimirLinhaAsteriscos();
                centralizarTextoComBordas("MODULO TRIBUNAL DA RELACAO");
                centralizarTextoComBordas("EM DESENVOLVIMENTO");
                imprimirLinhaAsteriscos();
                printf("\n** PRESSIONE QUALQUER TECLA PARA CONTINUAR                                                **\n");
                getch();
                flag = 0;
                break;
            case 3:
                system("cls");
                nivelMenu = 2;
                exibirMenuTribunalComarca(username, nivelAcesso);
                return;
            case 0:
                system("cls");
                nivelMenu = 0;
                exibirMenuPrincipal();
                return;
            default:
                flag = 1;
                break;
        }
    } while (1);
}

void exibirMenuTribunalComarca(const char *username, int nivelAcesso) {
    int escolha;
    
    do {
        system("cls");
        
        imprimirLinhaAsteriscos();
        centralizarTextoComBordas("TRIBUNAL DA COMARCA  MENU PRINCIPAL");
        centralizarTextoComBordas("");
        
        imprimirItemMenuEsquerda("[1]  GESTAO DE PESSOAS");
        imprimirItemMenuEsquerda("[2]  GESTAO DE PROCESSOS");
        imprimirItemMenuEsquerda("[3]  TIPOS DE PROCESSOS");
        imprimirItemMenuEsquerda("[4]  AUDIENCIAS");
        imprimirItemMenuEsquerda("[5]  MENU DEFESA");
        if (nivelAcesso <= 1) {
            imprimirItemMenuEsquerda("[6]  GERENCIAR USUARIOS");
        }
        imprimirItemMenuEsquerda("[0]  VOLTAR AO MENU ANTERIOR");
        
        centralizarTextoComBordas("");
        centralizarTextoComBordas("------------------------------------------------------------------------------------");
        printf("** Usuario: %-75s **\n", username);
        centralizarTextoComBordas("SISTEMA TRIBUNAL COMARCA");
        imprimirLinhaAsteriscos();
        
        printf("\n");
        printf("** ESCOLHA UMA OPCAO                                                                         **\n");
        printf("**                                                                                            **\n");
        printf("** ");
        
        if (scanf("%d", &escolha) != 1) {
            printf("** ENTRADA INVALIDA  INSIRA UM NUMERO VALIDO                                                 **\n");
            while (getchar() != '\n');
            continue;
        }
        
        getchar();
        
        switch(escolha) {
            case 1:
                if (nivelAcesso <= 2) {
                    menuPessoa(username);
                } else {
                    printf("\nAcesso negado! Permissao insuficiente.\n");
                    getch();
                }
                break;
            case 2:
                if (nivelAcesso <= 2) {
                    menuProcesso(username);
                } else {
                    printf("\nAcesso negado! Permissao insuficiente.\n");
                    getch();
                }
                break;
            case 3:
                if (nivelAcesso <= 2) {
                    menuTipoProcesso(username);
                } else {
                    printf("\nAcesso negado! Permissao insuficiente.\n");
                    getch();
                }
                break;
            case 4:
                if (nivelAcesso <= 2) {
                    menuAudiencia(username);
                } else {
                    printf("\nAcesso negado! Permissao insuficiente.\n");
                    getch();
                }
                break;
            case 5:
                if (nivelAcesso <= 2) {
                    menuDefesa(username);
                } else {
                    printf("\nAcesso negado! Permissao insuficiente.\n");
                    getch();
                }
                break;
            case 6:
                if (nivelAcesso <= 1) {
                    gerenciarUsuarios(username);
                } else {
                    printf("\nAcesso negado! Apenas administradores.\n");
                    getch();
                }
                break;
            case 0:
                system("cls");
                nivelMenu = 1;
                exibirMenuTribunal(username, nivelAcesso);
                return;
            default:
                system("cls");
                imprimirLinhaAsteriscos();
                centralizarTextoComBordas("OPCAO INVALIDA");
                imprimirLinhaAsteriscos();
                printf("\n** PRESSIONE QUALQUER TECLA PARA CONTINUAR                                                **\n");
                getch();
        }
    } while (1);
}

int main() {
    inicializarUsuarios();
    exibirMenuPrincipal();
    return 0;
}
