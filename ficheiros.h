#ifndef FICHEIROS_H
#define FICHEIROS_H
#include "pilha.h"
#include "estatisticas.h"
int inteiro(const char *s, int *v);
int decimal(const char *s, double *v);
int carregar_sensores(Sistema *s, const char *caminho);
int carregar_leituras(Sistema *s, Pilha *p, const char *caminho, const char *log);
int processar_leitura(Sistema *s, Pilha *p, Leitura l, const char *log);
int gravar_relatorio(const Sistema *s, const char *caminho);
#endif
