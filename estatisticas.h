#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H
#include "sensores.h"
#include "fila.h"
#include <stdio.h>
typedef struct { int quantidade; double media, minimo, maximo; } Estatistica;
int guardar(Sistema *s, Leitura l);
double maximo_recursivo(const double valores[], const unsigned char presente[], int hora);
Estatistica calcular(const Sistema *s, const Sensor *sensor);
void mostrar_estatisticas(FILE *saida, const Sistema *s);
void mostrar_matriz(const Sistema *s);
#endif
