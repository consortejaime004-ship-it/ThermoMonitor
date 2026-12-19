#include "pilha.h"
#include <stdlib.h>
#include <stdio.h>
void pilha_iniciar(Pilha *p) { p->topo=NULL; }
int empilhar(Pilha *p, Alarme a) {
    NoAlarme *n=malloc(sizeof *n); if(!n) return 0;
    n->dado=a; n->prox=p->topo; p->topo=n; return 1;
}
int ver_topo(const Pilha *p, Alarme *a) { if(!p->topo) return 0; *a=p->topo->dado; return 1; }
int desempilhar(Pilha *p, Alarme *a) {
    if(!ver_topo(p,a)) return 0;
    NoAlarme *n=p->topo; p->topo=n->prox; free(n); return 1;
}
void pilha_liberar(Pilha *p) { Alarme a; while(desempilhar(p,&a)) {} }
void mostrar_alarme(Alarme a) {
    printf("ALARME | ID %d | %s | %02dh | %.2f C (limite %.2f C)\n",a.leitura.id,a.nome,a.leitura.hora,a.leitura.valor,a.limite);
}
