#ifndef SENSORES_H
#define SENSORES_H
#include <stddef.h>
#define MAX_SENSORES 100
#define HORAS 24
#define TAM_NOME 64
typedef struct Sensor {
    int id, linha;
    char nome[TAM_NOME];
    double limite;
    struct Sensor *prox;
} Sensor;
typedef struct {
    Sensor *inicio;
    Sensor *indice[MAX_SENSORES]; /* ordenado por ID */
    int total;
    double matriz[MAX_SENSORES][HORAS];
    unsigned char presente[MAX_SENSORES][HORAS];
    unsigned char ocupada[MAX_SENSORES];
} Sistema;
void iniciar(Sistema *s);
Sensor *buscar(const Sistema *s, int id);
int inserir(Sistema *s, int id, const char *nome, double limite);
int remover(Sistema *s, int id);
void listar(const Sistema *s);
void liberar(Sistema *s);
#endif
