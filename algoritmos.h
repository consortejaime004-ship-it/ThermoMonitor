#ifndef ALGORITMOS_H
#define ALGORITMOS_H
#include "estatisticas.h"
typedef struct { const Sensor *sensor; Estatistica estat; } Classificado;
int ordenar_media(const Sistema *s, Classificado vetor[]);
void listar_media(const Sistema *s);
#endif
