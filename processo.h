#ifndef PROCESSO_H
#define PROCESSO_H

typedef struct {
    char idProcesso[15];
    int idTipoProcesso;
    char dataDeCadastro[20];
    char estadoDoProcesso[30];
    char descricao[500];
    char acusacao[300];
    char observacao[300];
} Processo;

void menuProcesso(const char *username);
void cadastrarProcesso(const char *username);
void pesquisarProcessoPorId(const char *username);
void listarTodosProcessos(const char *username);

#endif
