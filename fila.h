#ifndef FILA_H
#define FILA_H
#define CAP_FILA 8
typedef struct { int id, hora; double valor; } Leitura;
typedef struct { Leitura dados[CAP_FILA]; int inicio, fim, total; } Fila;
void fila_iniciar(Fila *f);
int enfileirar(Fila *f, Leitura l);
int desenfileirar(Fila *f, Leitura *l);
#endif
