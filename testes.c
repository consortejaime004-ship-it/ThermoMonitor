#include "ficheiros.h"
#include "algoritmos.h"
#include <assert.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
static int perto(double a,double b) { return fabs(a-b)<1e-8; }
static void teste_lista(void) {
    Sistema s; iniciar(&s);
    assert(!buscar(&s,1)); assert(!remover(&s,1));
    assert(inserir(&s,3,"B",30)==1); assert(inserir(&s,1,"A",35)==1); assert(inserir(&s,2,"C",40)==1);
    assert(s.total==3 && s.indice[0]->id==1 && s.indice[2]->id==3);
    assert(buscar(&s,2)->limite==40 && !buscar(&s,7));
    assert(!inserir(&s,2,"Duplicado",10)); assert(!inserir(&s,-1,"X",10)); assert(!inserir(&s,4,"",10));
    assert(guardar(&s,(Leitura){1,0,0})); int linha=buscar(&s,1)->linha;
    assert(remover(&s,1) && !buscar(&s,1)); assert(inserir(&s,5,"Novo",50)==1);
    assert(buscar(&s,5)->linha==linha && calcular(&s,buscar(&s,5)).quantidade==0);
    assert(remover(&s,3)); assert(remover(&s,5)); liberar(&s); assert(!s.total && !s.inicio);
    puts("[OK] Lista ligada, ID, pesquisa, remocao e reutilizacao da matriz");
}
static void teste_fila(void) {
    Fila f; Leitura l; fila_iniciar(&f); assert(!desenfileirar(&f,&l));
    for(int i=0;i<CAP_FILA;i++) assert(enfileirar(&f,(Leitura){i,0,i}));
    assert(!enfileirar(&f,(Leitura){99,0,0}));
    assert(desenfileirar(&f,&l) && l.id==0); assert(enfileirar(&f,(Leitura){8,0,8}));
    for(int i=1;i<=CAP_FILA;i++) assert(desenfileirar(&f,&l) && l.id==i);
    assert(!desenfileirar(&f,&l)); puts("[OK] Fila FIFO, cheia, vazia e retorno circular");
}
static void teste_pilha(void) {
    Pilha p; pilha_iniciar(&p); Alarme a={{1,8,40},"A",35}, b={{2,9,50},"B",40}, x;
    assert(!ver_topo(&p,&x)); assert(!desempilhar(&p,&x));
    assert(empilhar(&p,a)); assert(empilhar(&p,b)); assert(ver_topo(&p,&x) && x.leitura.id==2);
    assert(desempilhar(&p,&x) && x.leitura.id==2); assert(desempilhar(&p,&x) && x.leitura.id==1);
    assert(!desempilhar(&p,&x)); pilha_liberar(&p); puts("[OK] Pilha LIFO, consulta e remocao");
}
static void teste_estatisticas(void) {
    Sistema s; iniciar(&s); assert(inserir(&s,1,"A",35)==1); assert(inserir(&s,2,"B",40)==1); assert(inserir(&s,3,"C",50)==1);
    assert(!guardar(&s,(Leitura){1,24,1})); assert(!guardar(&s,(Leitura){99,1,1})); assert(!guardar(&s,(Leitura){1,1,NAN}));
    assert(guardar(&s,(Leitura){1,0,-5})); assert(guardar(&s,(Leitura){1,23,-1}));
    Estatistica e=calcular(&s,buscar(&s,1)); assert(e.quantidade==2 && perto(e.media,-3) && e.maximo==-1 && e.minimo==-5);
    assert(guardar(&s,(Leitura){1,23,0})); assert(calcular(&s,buscar(&s,1)).maximo==0);
    assert(guardar(&s,(Leitura){2,12,8}));
    Classificado v[MAX_SENSORES]; assert(ordenar_media(&s,v)==3 && v[0].sensor->id==2 && v[1].sensor->id==1 && v[2].sensor->id==3);
    assert(s.indice[0]->id==1); liberar(&s); puts("[OK] Matriz, negativos, zero, hora repetida, recursao e Bubble Sort");
}
static void teste_ficheiros(void) {
    Sistema s; Pilha p; iniciar(&s); pilha_iniciar(&p);
    int i; double d; assert(inteiro("12",&i)&&i==12); assert(!inteiro("12x",&i)); assert(!decimal("nan",&d)); assert(!decimal("1x",&d));
    remove("teste_temporario.log"); remove("teste_temporario.txt");
    assert(carregar_sensores(&s,"sensores.csv")==4); assert(carregar_leituras(&s,&p,"leituras.csv","teste_temporario.log")==12);
    Estatistica e=calcular(&s,buscar(&s,1)); assert(e.quantidade==3 && perto(e.media,31) && e.minimo==24 && e.maximo==39);
    Alarme a; assert(desempilhar(&p,&a)&&a.leitura.id==1); assert(desempilhar(&p,&a)&&a.leitura.id==2); assert(!ver_topo(&p,&a));
    assert(processar_leitura(&s,&p,(Leitura){1,13,35},"teste_temporario.log")==1 && !ver_topo(&p,&a));
    assert(gravar_relatorio(&s,"teste_temporario.txt"));
    FILE *f=fopen("teste_temporario.log","r"); assert(f); char b[256];
    assert(fgets(b,sizeof b,f)&&strncmp(b,"2;",2)==0); assert(fgets(b,sizeof b,f)&&strncmp(b,"1;",2)==0); assert(!fgets(b,sizeof b,f)); fclose(f);
    f=fopen("teste_temporario.txt","r"); assert(f&&fgets(b,sizeof b,f)&&strstr(b,"THERMOMONITOR")); fclose(f);
    f=fopen("teste_invalido.csv","w"); assert(f); fputs("id;hora;valor\n1;24;3\n99;1;2\n1;2;abc\n1;14;20\n",f); fclose(f);
    assert(carregar_leituras(&s,&p,"teste_invalido.csv","teste_temporario.log")==1);
    assert(carregar_sensores(&s,"ficheiro_inexistente_thermo.csv")==-1);
    remove("teste_temporario.log"); remove("teste_temporario.txt"); remove("teste_invalido.csv");
    pilha_liberar(&p); liberar(&s); puts("[OK] CSV, validacao, limite estrito, ordem dos alarmes, log e relatorio");
}
int main(void) {
    teste_lista(); teste_fila(); teste_pilha(); teste_estatisticas(); teste_ficheiros();
    puts("\nTODOS OS 5 GRUPOS DE TESTES PASSARAM."); return 0;
}
