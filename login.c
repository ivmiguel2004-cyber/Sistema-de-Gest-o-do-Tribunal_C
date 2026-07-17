#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "login.h"

#define ARQUIVO_USUARIOS "usuarios.dat"

Usuario usuariosPadrao[] = {
    {"admin", "admin123", 1},
    {"usuario", "user123", 2},
    {"visitante", "visita", 3}
};

int totalUsuarios = 3;

void imprimirLinhaLogin() {
    int i;
    for (i = 0; i < 50; i++) printf("=");
    printf("\n");
}

void cabecalhoLogin(const char *titulo) {
    system("cls");
    imprimirLinhaLogin();
    printf("     %s\n", titulo);
    imprimirLinhaLogin();
    printf("\n");
}

void inicializarUsuarios() {
    FILE *file = fopen(ARQUIVO_USUARIOS, "rb");
    
    if (!file) {
        file = fopen(ARQUIVO_USUARIOS, "wb");
        if (file) {
            fwrite(usuariosPadrao, sizeof(Usuario), totalUsuarios, file);
            fclose(file);
        }
    } else {
        fclose(file);
    }
}

int autenticarUsuario(char *username, char *password) {
    FILE *file = fopen(ARQUIVO_USUARIOS, "rb");
    Usuario usuario;
    
    if (!file) {
        inicializarUsuarios();
        file = fopen(ARQUIVO_USUARIOS, "rb");
        if (!file) return 0;
    }
    
    while (fread(&usuario, sizeof(Usuario), 1, file)) {
        if (strcmp(usuario.username, username) == 0 && 
            strcmp(usuario.password, password) == 0) {
            fclose(file);
            return usuario.nivelAcesso;
        }
    }
    
    fclose(file);
    return 0;
}

void exibirTelaLogin() {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    int tentativas = 0;
    const int MAX_TENTATIVAS = 3;
    int i;
    char ch;
    int nivelAcesso;
    
    do {
        cabecalhoLogin("SISTEMA DE LOGIN - TRIBUNAL");
        
        printf("\n");
        printf("     Usuario: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';
        
        printf("     Senha: ");
        
        i = 0;
        while ((ch = getch()) != '\r') {
            if (ch == '\b') {
                if (i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if (i < MAX_PASSWORD - 1) {
                password[i++] = ch;
                printf("*");
            }
        }
        password[i] = '\0';
        printf("\n");
        
        nivelAcesso = autenticarUsuario(username, password);
        
        if (nivelAcesso > 0) {
            printf("\n");
            imprimirLinhaLogin();
            printf("     LOGIN BEM-SUCEDIDO!\n");
            printf("     Bem-vindo, %s!\n", username);
            imprimirLinhaLogin();
            
            printf("\nPressione qualquer tecla para continuar...");
            getch();
            
            extern void exibirMenuPrincipalComUsuario(const char *username, int nivelAcesso);
            exibirMenuPrincipalComUsuario(username, nivelAcesso);
            return;
        } else {
            tentativas++;
            printf("\n");
            imprimirLinhaLogin();
            printf("     ERRO: Usuario ou senha invalidos!\n");
            printf("     Tentativa %d de %d\n", tentativas, MAX_TENTATIVAS);
            imprimirLinhaLogin();
            
            if (tentativas < MAX_TENTATIVAS) {
                printf("\nPressione qualquer tecla para tentar novamente...");
                getch();
            } else {
                printf("\nNumero maximo de tentativas excedido!\n");
                printf("Sistema encerrado por seguranca.\n");
                printf("\nPressione qualquer tecla para sair...");
                getch();
                exit(0);
            }
        }
    } while (tentativas < MAX_TENTATIVAS);
}

void cadastrarUsuario() {
    FILE *file = fopen(ARQUIVO_USUARIOS, "ab");
    
    cabecalhoLogin("CADASTRAR NOVO USUARIO");
    
    if (!file) {
        printf("Erro ao abrir arquivo de usuarios.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    Usuario novoUsuario;
    
    printf("Nome de usuario: ");
    fgets(novoUsuario.username, sizeof(novoUsuario.username), stdin);
    novoUsuario.username[strcspn(novoUsuario.username, "\n")] = '\0';
    
    FILE *verifica = fopen(ARQUIVO_USUARIOS, "rb");
    Usuario existente;
    if (verifica) {
        while (fread(&existente, sizeof(Usuario), 1, verifica)) {
            if (strcmp(existente.username, novoUsuario.username) == 0) {
                printf("\nERRO: Usuario ja existe!\n");
                fclose(verifica);
                fclose(file);
                printf("\nPressione qualquer tecla...");
                getch();
                return;
            }
        }
        fclose(verifica);
    }
    
    printf("Senha: ");
    fgets(novoUsuario.password, sizeof(novoUsuario.password), stdin);
    novoUsuario.password[strcspn(novoUsuario.password, "\n")] = '\0';
    
    printf("\nNivel de acesso:\n");
    printf("1 - Administrador\n");
    printf("2 - Usuario Normal\n");
    printf("3 - Visitante\n");
    printf("Escolha: ");
    scanf("%d", &novoUsuario.nivelAcesso);
    getchar();
    
    fwrite(&novoUsuario, sizeof(Usuario), 1, file);
    fclose(file);
    
    printf("\n");
    imprimirLinhaLogin();
    printf("     USUARIO CADASTRADO COM SUCESSO!\n");
    imprimirLinhaLogin();
    
    printf("\nPressione qualquer tecla...");
    getch();
}

void listarUsuarios() {
    FILE *file = fopen(ARQUIVO_USUARIOS, "rb");
    
    cabecalhoLogin("LISTA DE USUARIOS CADASTRADOS");
    
    if (!file) {
        printf("Nenhum usuario cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    Usuario usuario;
    int contador = 0;
    char nivelStr[20];
    
    printf("\n%-20s %-15s %-10s\n", "USUARIO", "SENHA", "NIVEL");
    printf("-------------------------------------------------\n");
    
    while (fread(&usuario, sizeof(Usuario), 1, file)) {
        contador++;
        
        switch(usuario.nivelAcesso) {
            case 1: strcpy(nivelStr, "Admin"); break;
            case 2: strcpy(nivelStr, "Usuario"); break;
            case 3: strcpy(nivelStr, "Visitante"); break;
            default: strcpy(nivelStr, "Desconhecido");
        }
        
        printf("%-20s %-15s %-10s\n", 
               usuario.username, 
               "********",
               nivelStr);
    }
    
    fclose(file);
    
    if (contador == 0) {
        printf("Nenhum usuario cadastrado.\n");
    } else {
        printf("\nTotal: %d usuario(s)\n", contador);
    }
    
    printf("\nPressione qualquer tecla...");
    getch();
}

void removerUsuario() {
    FILE *file = fopen(ARQUIVO_USUARIOS, "rb");
    FILE *tempFile;
    Usuario usuario;
    char usernameRemover[MAX_USERNAME];
    int encontrado = 0;
    int totalUsuarios = 0;
    
    cabecalhoLogin("REMOVER USUARIO");
    
    if (!file) {
        printf("Nenhum usuario cadastrado.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    printf("\nUsuarios cadastrados:\n");
    printf("--------------------\n");
    
    while (fread(&usuario, sizeof(Usuario), 1, file)) {
        totalUsuarios++;
        char nivelStr[20];
        
        switch(usuario.nivelAcesso) {
            case 1: strcpy(nivelStr, "Admin"); break;
            case 2: strcpy(nivelStr, "Usuario"); break;
            case 3: strcpy(nivelStr, "Visitante"); break;
            default: strcpy(nivelStr, "Desconhecido");
        }
        
        printf("%-20s (Nivel: %s)\n", usuario.username, nivelStr);
    }
    
    fclose(file);
    
    if (totalUsuarios == 0) {
        printf("Nenhum usuario para remover.\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    printf("\nNome do usuario a remover: ");
    fgets(usernameRemover, sizeof(usernameRemover), stdin);
    usernameRemover[strcspn(usernameRemover, "\n")] = '\0';
    
    if (strcmp(usernameRemover, "admin") == 0) {
        printf("\nERRO: Nao e possivel remover o usuario administrador principal!\n");
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    file = fopen(ARQUIVO_USUARIOS, "rb");
    tempFile = fopen("temp_usuarios.dat", "wb");
    
    if (!file || !tempFile) {
        printf("Erro ao processar arquivos.\n");
        if (file) fclose(file);
        if (tempFile) fclose(tempFile);
        printf("\nPressione qualquer tecla...");
        getch();
        return;
    }
    
    while (fread(&usuario, sizeof(Usuario), 1, file)) {
        if (strcmp(usuario.username, usernameRemover) == 0) {
            encontrado = 1;
            printf("\nUsuario '%s' removido com sucesso!\n", usuario.username);
        } else {
            fwrite(&usuario, sizeof(Usuario), 1, tempFile);
        }
    }
    
    fclose(file);
    fclose(tempFile);
    
    if (encontrado) {
        remove(ARQUIVO_USUARIOS);
        rename("temp_usuarios.dat", ARQUIVO_USUARIOS);
    } else {
        remove("temp_usuarios.dat");
        printf("\nUsuario '%s' nao encontrado.\n", usernameRemover);
    }
    
    printf("\nPressione qualquer tecla...");
    getch();
}

void menuLogin() {
    int escolha;
    
    do {
        cabecalhoLogin("MENU DE LOGIN - SISTEMA TRIBUNAL");
        
        printf("     1. Entrar no Sistema\n");
        printf("     2. Cadastrar Novo Usuario\n");
        printf("     3. Listar Usuarios\n");
        printf("     4. Sair\n");
        
        imprimirLinhaLogin();
        printf("\nEscolha: ");
        
        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida!\n");
            while (getchar() != '\n');
            printf("Pressione qualquer tecla...");
            getch();
            continue;
        }
        getchar();
        
        switch (escolha) {
            case 1:
                exibirTelaLogin();
                break;
            case 2:
                cadastrarUsuario();
                break;
            case 3:
                listarUsuarios();
                break;
            case 4:
                printf("\nSistema encerrado.\n");
                printf("Pressione qualquer tecla...");
                getch();
                exit(0);
            default:
                printf("\nOpcao invalida!\n");
                printf("Pressione qualquer tecla...");
                getch();
                break;
        }
    } while (escolha != 1);
}

void gerenciarUsuarios(const char *username) {
    int escolha;
    
    do {
        cabecalhoLogin("GERENCIAMENTO DE USUARIOS");
        printf("     Administrador: %s\n\n", username);
        
        printf("     1. Cadastrar Novo Usuario\n");
        printf("     2. Listar Usuarios\n");
        printf("     3. Remover Usuario\n");
        printf("     4. Voltar\n");
        
        imprimirLinhaLogin();
        printf("\nEscolha: ");
        
        scanf("%d", &escolha);
        getchar();
        
        switch (escolha) {
            case 1:
                cadastrarUsuario();
                break;
            case 2:
                listarUsuarios();
                break;
            case 3:
                removerUsuario();
                break;
            case 4:
                return;
            default:
                printf("\nOpcao invalida!\n");
                printf("Pressione qualquer tecla...");
                getch();
                break;
        }
    } while (escolha != 4);
}
