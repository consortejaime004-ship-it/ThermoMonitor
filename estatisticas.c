#include "estatisticas.h"
#include <math.h>
int guardar(Sistema *s, Leitura l) {
    Sensor *p=buscar(s,l.id);
    if(!p || l.hora<0 || l.hora>=HORAS || !isfinite(l.valor)) return 0;
    s->matriz[p->linha][l.hora]=l.valor; s->presente[p->linha][l.hora]=1; return 1;
}
/* -INFINITY representa ausencia, inclusive quando todas as leituras sao negativas. */
double maximo_recursivo(const double v[], const unsigned char tem[], int h) {
    if(h==HORAS) return -INFINITY;
    double resto=maximo_recursivo(v,tem,h+1);
    if(tem[h] && v[h]>resto) return v[h];
    return resto;
}
Estatistica calcular(const Sistema *s, const Sensor *p) {
    Estatistica e={0,0,0,0};
    int k=p->linha;
    for(int h=0;h<HORAS;h++) if(s->presente[k][h]) {
        double v=s->matriz[k][h];
        if(!e.quantidade || v<e.minimo) e.minimo=v;
        e.quantidade++;
        /* Media incremental evita somar muitos valores grandes. */
        e.media=e.media*((double)(e.quantidade-1)/e.quantidade)+v/e.quantidade;
    }
    if(e.quantidade) e.maximo=maximo_recursivo(s->matriz[k],s->presente[k],0);
    return e;
}
void mostrar_estatisticas(FILE *saida, const Sistema *s) {
    fprintf(saida,"%-5s %-26s %5s %10s %10s %10s\n","ID","SENSOR","HORAS","MEDIA","MINIMO","MAXIMO");
    for(int i=0;i<s->total;i++) {
        const Sensor *p=s->indice[i]; Estatistica e=calcular(s,p);
        if(e.quantidade) fprintf(saida,"%-5d %-26s %5d %10.2f %10.2f %10.2f\n",p->id,p->nome,e.quantidade,e.media,e.minimo,e.maximo);
        else fprintf(saida,"%-5d %-26s %5d %10s %10s %10s\n",p->id,p->nome,0,"--","--","--");
    }
}
void mostrar_matriz(const Sistema *s) {
    for(int i=0;i<s->total;i++) {
        const Sensor *p=s->indice[i]; printf("\nID %d - %s\n",p->id,p->nome);
        for(int h=0;h<HORAS;h++) {
            if(s->presente[p->linha][h]) printf("%02dh: %7.2f  ",h,s->matriz[p->linha][h]);
            else printf("%02dh:      --  ",h);
            if(h%4==3) putchar('\n');
        }
    }
}
