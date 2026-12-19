#include "sensores.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
void iniciar(Sistema *s) { memset(s, 0, sizeof *s); }
/* Pesquisa binaria no indice ordenado, nao directamente na lista. */
Sensor *buscar(const Sistema *s, int id) {
    int e=0, d=s->total-1;
    while(e<=d) {
        int m=e+(d-e)/2;
        if(s->indice[m]->id==id) return s->indice[m];
        if(s->indice[m]->id<id) e=m+1; else d=m-1;
    }
    return NULL;
}
/* 1: sucesso; 0: dados invalidos/ID repetido/capacidade; -1: memoria. */
int inserir(Sistema *s, int id, const char *nome, double limite) {
    if(id<=0 || !nome || !*nome || strlen(nome)>=TAM_NOME ||
       strpbrk(nome,";\r\n") || !isfinite(limite) || buscar(s,id) || s->total==MAX_SENSORES) return 0;
    int linha=0, pos=s->total;
    while(s->ocupada[linha]) linha++;
    Sensor *novo=malloc(sizeof *novo);
    if(!novo) return -1;
    novo->id=id; novo->linha=linha; novo->limite=limite;
    strcpy(novo->nome,nome);
    novo->prox=s->inicio; s->inicio=novo;
    s->ocupada[linha]=1;
    memset(s->presente[linha],0,sizeof s->presente[linha]);
    memset(s->matriz[linha],0,sizeof s->matriz[linha]);
    while(pos>0 && s->indice[pos-1]->id>id) { s->indice[pos]=s->indice[pos-1]; pos--; }
    s->indice[pos]=novo; s->total++;
    return 1;
}
int remover(Sistema *s, int id) {
    Sensor **p=&s->inicio;
    while(*p && (*p)->id!=id) p=&(*p)->prox;
    if(!*p) return 0;
    Sensor *alvo=*p; *p=alvo->prox;
    int i=0; while(s->indice[i]!=alvo) i++;
    for(; i<s->total-1; i++) s->indice[i]=s->indice[i+1];
    s->indice[--s->total]=NULL;
    s->ocupada[alvo->linha]=0;
    memset(s->presente[alvo->linha],0,sizeof s->presente[alvo->linha]);
    memset(s->matriz[alvo->linha],0,sizeof s->matriz[alvo->linha]);
    free(alvo); return 1;
}
void listar(const Sistema *s) {
    if(!s->inicio) puts("Nenhum sensor registado.");
    printf("%-6s %-30s %s\n","ID","NOME","LIMITE (C)");
    for(const Sensor *p=s->inicio;p;p=p->prox) printf("%-6d %-30s %.2f\n",p->id,p->nome,p->limite);
}
void liberar(Sistema *s) {
    while(s->inicio) { Sensor *p=s->inicio; s->inicio=p->prox; free(p); }
    iniciar(s);
}
