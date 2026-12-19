#include "ficheiros.h"
#include "algoritmos.h"
#include <stdio.h>
#include <string.h>
static int ler(const char *mensagem,char *b,int n) {
    printf("%s",mensagem);
    if(!fgets(b,n,stdin)) return 0;
    if(!strchr(b,'\n') && !feof(stdin)) { int c; while((c=getchar())!=EOF && c!='\n') {} puts("Entrada demasiado longa."); return -1; }
    b[strcspn(b,"\r\n")]='\0'; return 1;
}
static int ler_id(int *id) { char b[80]; return ler("ID: ",b,sizeof b)==1 && inteiro(b,id) && *id>0; }
static void menu(void) {
    puts("\n======================================================");
    puts(" THERMOMONITOR | Monitor de Sensores | UNISOM");
    puts("======================================================");
    puts(" 1  Carregar sensores.csv\n 2  Inserir sensor\n 3  Remover sensor\n 4  Listar sensores\n 5  Carregar e processar leituras.csv\n 6  Mostrar estatisticas\n 7  Ver alarme mais recente\n 8  Retirar alarme mais recente\n 9  Pesquisar sensor por ID\n10  Ordenar sensores pela media\n11  Gerar relatorio.txt\n12  Mostrar matriz de leituras\n 0  Sair");
}
int main(void) {
    Sistema s; Pilha p; iniciar(&s); pilha_iniciar(&p);
    char b[80],nome[TAM_NOME]; int op,id,r; double limite; Alarme a;
    for(;;) {
        menu(); r=ler("Opcao: ",b,sizeof b); if(!r) break;
        if(r<0 || !inteiro(b,&op)) { puts("Opcao invalida."); continue; }
        if(op==0) break;
        switch(op) {
            case 1: carregar_sensores(&s,"sensores.csv"); break;
            case 2:
                if(!ler_id(&id) || ler("Nome: ",nome,sizeof nome)!=1 || ler("Limite (C, use ponto): ",b,sizeof b)!=1 || !decimal(b,&limite)) { puts("Dados invalidos."); break; }
                r=inserir(&s,id,nome,limite);
                puts(r==1?"Sensor inserido.":r<0?"Erro de memoria.":"Sensor rejeitado (dados, duplicado ou capacidade)."); break;
            case 3: if(ler_id(&id)) puts(remover(&s,id)?"Sensor removido.":"Sensor nao encontrado."); else puts("ID invalido."); break;
            case 4: listar(&s); break;
            case 5: carregar_leituras(&s,&p,"leituras.csv","alarmes.log"); break;
            case 6: mostrar_estatisticas(stdout,&s); break;
            case 7: if(ver_topo(&p,&a)) mostrar_alarme(a); else puts("Pilha vazia."); break;
            case 8: if(desempilhar(&p,&a)) { puts("Alarme retirado:"); mostrar_alarme(a); } else puts("Pilha vazia."); break;
            case 9:
                if(ler_id(&id)) { Sensor *x=buscar(&s,id); if(x) printf("Encontrado: %d | %s | limite %.2f C\n",x->id,x->nome,x->limite); else puts("Sensor nao encontrado."); } else puts("ID invalido."); break;
            case 10: listar_media(&s); break;
            case 11: if(gravar_relatorio(&s,"relatorio.txt")) puts("Relatorio gravado: relatorio.txt"); break;
            case 12: mostrar_matriz(&s); break;
            default: puts("Opcao invalida.");
        }
    }
    pilha_liberar(&p); liberar(&s); puts("Sistema encerrado. Memoria libertada."); return 0;
}
