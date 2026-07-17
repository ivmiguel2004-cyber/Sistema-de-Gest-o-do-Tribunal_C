#ifndef PESSOA_H
#define PESSOA_H

typedef struct {
    int id;
    char nomePessoa[100];
    int idTipoPessoa;
    char biPessoa[20];
    char morada[200];
    char genero[20];
    char nacionalidade[50];
    char dataNascimentoPessoa[11];
    char telefonePessoa[15];
} Pessoa;

void menuPessoa(const char *username);
void cadastrarPessoa(const char *username);
void pesquisarPessoaPorId(const char *username);
void listarPessoas(const char *username);
void apagarPessoaPorId(const char *username);
void editarPessoaPorId(const char *username);
const char* obterDescricaoTipoPessoa(int idTipoPessoa);

#endif
