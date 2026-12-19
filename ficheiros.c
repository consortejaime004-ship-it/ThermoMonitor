#include "ficheiros.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <ctype.h>
int inteiro(const char *s, int *v) {
    char *fim; errno=0; long n=strtol(s,&fim,10);
    if(fim==s || errno || n<INT_MIN || n>INT_MAX) return 0;
    while(isspace((unsigned char)*fim)) fim++;
    if(*fim) return 0;
    *v=(int)n; return 1;
}
int decimal(const char *s, double *v) {
    char *fim; errno=0; double n=strtod(s,&fim);
    if(fim==s || errno || !isfinite(n)) return 0;
    while(isspace((unsigned char)*fim)) fim++;
    if(*fim) return 0;
    *v=n; return 1;
}
/* Le uma linha inteira. Linhas demasiado longas sao descartadas. */
static int linha(FILE *f, char *b, int tam) {
    if(!fgets(b,tam,f)) return 0;
    if(!strchr(b,'\n') && !feof(f)) { int c; while((c=fgetc(f))!=EOF && c!='\n') {} return -1; }
    b[strcspn(b,"\r\n")]='\0'; return 1;
}
static int campos(char *b, char **a, char **c, char **d) {
    *a=b; *c=strchr(b,';'); if(!*c) return 0;
    *(*c)++='\0'; *d=strchr(*c,';'); if(!*d) return 0;
    *(*d)++='\0'; return !strchr(*d,';') && **a && **c && **d;
}
int carregar_sensores(Sistema *s,const char *caminho) {
    FILE *f=fopen(caminho,"r"); if(!f) { perror(caminho); return -1; }
    char b[256], *a,*c,*d; int r,num=0,ok=0,erros=0;
    while((r=linha(f,b,sizeof b))!=0) {
        num++;
        if(r==1 && (num==1 && strcmp(b,"id;nome;limite")==0)) continue;
        if(r==1 && !*b) continue;
        int id; double limite;
        if(r<0 || !campos(b,&a,&c,&d) || !inteiro(a,&id) || !decimal(d,&limite)) r=0;
        else r=inserir(s,id,c,limite);
        if(r==1) ok++;
        else { erros++; fprintf(stderr,"Sensor rejeitado na linha %d (%s).\n",num,r<0?"memoria":"dados invalidos, duplicado ou capacidade"); }
    }
    int falha=ferror(f); if(fclose(f)!=0) falha=1;
    printf("Sensores inseridos: %d | Rejeitados: %d\n",ok,erros);
    if(falha) { fputs("Erro de leitura/fecho do CSV.\n",stderr); return -1; }
    return ok;
}
/* 1 normal; 2 alarme registado; -1 erro de entrada; -2 erro de memoria/log. */
int processar_leitura(Sistema *s,Pilha *p,Leitura l,const char *log) {
    Sensor *sensor=buscar(s,l.id);
    if(!sensor || l.hora<0 || l.hora>=HORAS || !isfinite(l.valor)) return -1;
    if(l.valor>sensor->limite) {
        Alarme a={l,"",sensor->limite}; strcpy(a.nome,sensor->nome);
        if(!empilhar(p,a)) { fputs("Sem memoria para alarme; leitura rejeitada.\n",stderr); return -2; }
        guardar(s,l);
        FILE *f=fopen(log,"a");
        if(!f) { perror(log); fputs("Alarme permanece na pilha.\n",stderr); return -2; }
        int erro=fprintf(f,"%d;%s;%02d;%0.2f;%0.2f\n",l.id,a.nome,l.hora,l.valor,a.limite)<0;
        if(fclose(f)!=0) erro=1;
        if(erro) { fputs("Erro ao gravar alarme.\n",stderr); return -2; }
        return 2;
    }
    guardar(s,l); return 1;
}
static void drenar(Sistema *s,Pilha *p,Fila *f,const char *log,int *normais,int *alarmes,int *erros) {
    Leitura l;
    while(desenfileirar(f,&l)) {
        int r=processar_leitura(s,p,l,log);
        if(r==1) (*normais)++; else if(r==2) (*alarmes)++;
        else { (*erros)++; fprintf(stderr,"Falha na leitura ID %d, hora %d.\n",l.id,l.hora); }
    }
}
int carregar_leituras(Sistema *s,Pilha *p,const char *caminho,const char *log) {
    FILE *arq=fopen(caminho,"r"); if(!arq) { perror(caminho); return -1; }
    Fila f; fila_iniciar(&f);
    char b[256], *a,*c,*d; int r,num=0,normais=0,alarmes=0,erros=0;
    while((r=linha(arq,b,sizeof b))!=0) {
        num++;
        if(r==1 && num==1 && strcmp(b,"id;hora;valor")==0) continue;
        if(r==1 && !*b) continue;
        Leitura l;
        if(r<0 || !campos(b,&a,&c,&d) || !inteiro(a,&l.id) || !inteiro(c,&l.hora) || !decimal(d,&l.valor) || l.hora<0 || l.hora>=HORAS || !buscar(s,l.id)) {
            erros++; fprintf(stderr,"Leitura rejeitada na linha %d.\n",num); continue;
        }
        /* Se cheia, processa o mais antigo e insere a leitura nova. */
        if(!enfileirar(&f,l)) {
            Leitura antiga; desenfileirar(&f,&antiga);
            int resultado=processar_leitura(s,p,antiga,log);
            if(resultado==1) normais++; else if(resultado==2) alarmes++; else erros++;
            enfileirar(&f,l);
        }
    }
    drenar(s,p,&f,log,&normais,&alarmes,&erros);
    int falha=ferror(arq); if(fclose(arq)!=0) falha=1;
    printf("Leituras normais: %d | Alarmes gravados: %d | Rejeitadas/falhas: %d\n",normais,alarmes,erros);
    if(falha) { fputs("Erro de leitura/fecho do CSV.\n",stderr); return -1; }
    return normais+alarmes;
}
int gravar_relatorio(const Sistema *s,const char *caminho) {
    FILE *f=fopen(caminho,"w"); if(!f) { perror(caminho); return 0; }
    fprintf(f,"THERMOMONITOR - RELATORIO DE ESTATISTICAS\nTemperaturas em graus Celsius | Ultima leitura por sensor/hora\n\n");
    mostrar_estatisticas(f,s);
    int erro=ferror(f); if(fclose(f)!=0) erro=1;
    if(erro) { fputs("Erro ao gravar relatorio.\n",stderr); return 0; }
    return 1;
}
