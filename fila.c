#include "fila.h"
void fila_iniciar(Fila *f) { f->inicio=f->fim=f->total=0; }
int enfileirar(Fila *f, Leitura l) {
    if(f->total==CAP_FILA) return 0;
    f->dados[f->fim]=l; f->fim=(f->fim+1)%CAP_FILA; f->total++; return 1;
}
int desenfileirar(Fila *f, Leitura *l) {
    if(!f->total) return 0;
    *l=f->dados[f->inicio]; f->inicio=(f->inicio+1)%CAP_FILA; f->total--; return 1;
}
