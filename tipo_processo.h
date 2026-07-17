#ifndef TIPO_PROCESSO_H
#define TIPO_PROCESSO_H

typedef struct {
    int id;
    char nome[100];
    char descricao[300];
} TipoProcesso;

void menuTipoProcesso(const char *username);
void cadastrarTipoProcesso(const char *username);
void listarTiposProcesso(const char *username);
void pesquisarTipoProcesso(const char *username);
void mostrarEstatisticasTipos(const char *username);

#endif
