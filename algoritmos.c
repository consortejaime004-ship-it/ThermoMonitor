#include "algoritmos.h"
/* Bubble Sort decrescente; sem leituras no fim; desempate por ID. */
static int trocar(Classificado a, Classificado b) {
    if(!a.estat.quantidade && b.estat.quantidade) return 1;
    if(a.estat.quantidade && !b.estat.quantidade) return 0;
    if(a.estat.media!=b.estat.media) return a.estat.media<b.estat.media;
    return a.sensor->id>b.sensor->id;
}
int ordenar_media(const Sistema *s, Classificado v[]) {
    for(int i=0;i<s->total;i++) { v[i].sensor=s->indice[i]; v[i].estat=calcular(s,v[i].sensor); }
    for(int fim=s->total-1;fim>0;fim--) {
        int mudou=0;
        for(int j=0;j<fim;j++) if(trocar(v[j],v[j+1])) {
            Classificado aux=v[j]; v[j]=v[j+1]; v[j+1]=aux; mudou=1;
        }
        if(!mudou) break;
    }
    return s->total;
}
void listar_media(const Sistema *s) {
    Classificado v[MAX_SENSORES]; int n=ordenar_media(s,v);
    puts("Sensores por media (maior -> menor):");
    for(int i=0;i<n;i++) {
        printf("%d | %s | ",v[i].sensor->id,v[i].sensor->nome);
        if(v[i].estat.quantidade) printf("%.2f C\n",v[i].estat.media); else puts("Sem leituras");
    }
}
