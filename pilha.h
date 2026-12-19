#ifndef PILHA_H
#define PILHA_H
#include "sensores.h"
#include "fila.h"
typedef struct { Leitura leitura; char nome[TAM_NOME]; double limite; } Alarme;
typedef struct NoAlarme { Alarme dado; struct NoAlarme *prox; } NoAlarme;
typedef struct { NoAlarme *topo; } Pilha;
void pilha_iniciar(Pilha *p);
int empilhar(Pilha *p, Alarme a);
int ver_topo(const Pilha *p, Alarme *a);
int desempilhar(Pilha *p, Alarme *a);
void pilha_liberar(Pilha *p);
void mostrar_alarme(Alarme a);
#endif
