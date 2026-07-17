#ifndef LOGIN_H
#define LOGIN_H

#define MAX_USERS 10
#define MAX_USERNAME 20
#define MAX_PASSWORD 20

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    int nivelAcesso;
} Usuario;

int autenticarUsuario(char *username, char *password);
void menuLogin();
void cadastrarUsuario();
void listarUsuarios();
void inicializarUsuarios();
void exibirTelaLogin();
void gerenciarUsuarios(const char *username);
void removerUsuario();

#endif
