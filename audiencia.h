#ifndef AUDIENCIA_H
#define AUDIENCIA_H

typedef struct {
    int id;
    char idProcesso[15];
    char data[11];
    char hora[6];
    char sala[30];
    char juiz[100];
    char resultado[200];
    char dataDefesa[11];
} Audiencia;

void menuAudiencia(const char *username);
void marcarAudiencia(const char *username);
void listarAudiencias(const char *username);
void pesquisarAudiencias(const char *username);
void listarAudienciasHoje(const char *username);
void gerarRelatorioMensal(const char *username);

int validarHora(const char *hora);
int validarDataAudiencia(const char *data);
int validarDataDefesa(const char *data);
int verificarConflitoHorario(const char *data, const char *hora, const char *sala);
const char* obterDiaSemana(const char *data);
void registrarLogAudiencia(const char *username, const char *acao, int idAudiencia);

#endif
