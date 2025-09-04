#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXR 1000
#define MAXS 31
#define CMD 6

typedef enum {r_date, r_partenza, r_capolinea, r_ritardo, r_ritardo_tot, r_fine} comando;

typedef struct{
    int a;
    int m;
    int g;
} data;

typedef struct{
    int h;
    int m;
    int s;
} ora;

typedef struct {
    char codice[MAXS];
    char partenza[MAXS];
    char destinazione[MAXS];
    char data[MAXS];
    char ora_partenza[MAXS];
    char ora_arrivo[MAXS];
    int ritardo;
    data d;
    ora o;
} corse;

typedef struct{
  int dim;
  corse elenco[MAXR];
}tabella;

comando leggiComando(char comandi[][MAXS]);
void selezionaDati(tabella tab, comando cmd);
tabella leggiFile();
int confrontaDate1(data d1, data d2);
void stampa(corse c);

comando leggiComando(char comandi[][MAXS]){
  char cmd[MAXS];
  int i = 0;

  printf("Comando: ");
  scanf("%s", cmd);
  
  for(i=0; i<CMD; i++){
    if(strcmp(cmd,comandi[i])==0){
      return (comando) i;
    }
  }
  return -1;
}

tabella leggiFile(){
  tabella tab;
  int i = 0;

  FILE *fp;
  fp = fopen("corse.txt", "r");
  if(fp == NULL){
    exit(-1);
  }

  fscanf(fp, "%d", &tab.dim);
  for(i=0; i<tab.dim; i++){
    fscanf(fp, "%s %s %s %s %s %s %d", tab.elenco[i].codice, tab.elenco[i].partenza, tab.elenco[i].destinazione, tab.elenco[i].data, tab.elenco[i].ora_partenza, tab.elenco[i].ora_arrivo, &tab.elenco[i].ritardo);
    sscanf(tab.elenco[i].data, "%d/%d/%d", &tab.elenco[i].d.a, &tab.elenco[i].d.m, &tab.elenco[i].d.g);
    sscanf(tab.elenco[i].ora_arrivo, "%d:%d:%d", &tab.elenco[i].o.h, &tab.elenco[i].o.m, &tab.elenco[i].o.s);
    sscanf(tab.elenco[i].ora_partenza, "%d:%d:%d", &tab.elenco[i].o.h, &tab.elenco[i].o.m, &tab.elenco[i].o.s);
  }

  return tab;
}


void selezionaDati(tabella tab, comando cmd){
  data d1, d2;
  char exp[MAXS];
  if(cmd == r_date){
    printf("Inserisci data partenza: ");
    scanf("%d/%d/%d", &d1.a, &d1.m, &d1.g);
    printf("Inserisci data arrivo: ");
    scanf("%d/%d/%d", &d2.a, &d2.m, &d2.g);
  }
  else if(cmd == r_partenza){
    printf("Inserisci fermata di partenza:");
    scanf("%s",exp);
  }
  else if(cmd == r_capolinea){
    printf("Inserisci fermata di destinazione:");
    scanf("%s",exp);
  }
  else if(cmd == r_ritardo){
    printf("Inserisci data partenza: ");
    scanf("%d/%d/%d", &d1.a, &d1.m, &d1.g);
    printf("Inserisci data arrivo: ");
    scanf("%d/%d/%d", &d2.a, &d2.m, &d2.g);
  }
  else if(cmd == r_ritardo_tot){
    printf("Inserisci il codice della tratta: ");
    scanf("%s", exp);
  }

  int i = 0;
  int tot = 0;
  for(i=0; i<tab.dim; i++){
    switch(cmd){
      case r_date:
        if(confrontaDate1(d1,tab.elenco[i].d)<=0 && confrontaDate1(tab.elenco[i].d, d2)<=0){
          stampa(tab.elenco[i]);
        }
      break;

      case r_partenza:
       if(tab.elenco[i].partenza==exp){
         stampa(tab.elenco[i]);
       }
      break;

      case r_capolinea:
        if(tab.elenco[i].destinazione==exp){
           stampa(tab.elenco[i]);
         }
      break;

      case r_ritardo:
        if(confrontaDate1(d1,tab.elenco[i].d)<=0 && confrontaDate1(tab.elenco[i].d, d2)<=0 && tab.elenco[i].ritardo>0){
          stampa(tab.elenco[i]);
        }
      break;

      case r_ritardo_tot:
        if(tab.elenco[i].codice==exp){
          tot += tab.elenco[i].ritardo;
        }
      break;

      case r_fine:
        printf("Fine programma");
      break;
    }
  }

  if(cmd == r_ritardo_tot){
    printf("Ritardo totale: %d", tot);
  }
}

int confrontaDate1(data d1, data d2){
  if(d1.a != d2.a) return (d1.a-d2.a);
  else if(d1.m != d2.m) return (d1.m-d2.m);
  else if(d1.g != d2.g) return (d1.g-d2.g);
  return 0;
}

void stampa(corse c){
  printf("Tratta %s, con partenza da %s e arrivo a %s, in data %d/%d/%d, partenza alle ore %s, arrivo alle ore %s, con ritardo %d", c.codice, c.partenza, c.destinazione, c.d.a, c.d.m, c.d.g, c.ora_partenza, c.ora_arrivo, c.ritardo);
}

int main(void) {
  char comandi[][MAXS] = {"data", "partenza", "capolinea", "ritardo", "ritardo_tot", "fine"};

  comando com;
  tabella tab;
  FILE *fp;

  int n_corse = 0;
  int continua = 1, i = 0;

  fp = fopen("corse.txt", "r");

  tab = leggiFile();
  
  do{
    com = leggiComando(comandi);
    switch(com){
      case r_date:
        selezionaDati(tab, r_date);
      break;

      case r_partenza:
        selezionaDati(tab, r_partenza);
      break;

      case r_capolinea:
        selezionaDati(tab, r_capolinea);
      break;

      case r_ritardo:
        selezionaDati(tab, r_ritardo);
      break;

      case r_ritardo_tot:
        selezionaDati(tab, r_ritardo_tot);
      break;

      case r_fine:
        continua = 0;
      break;
    }
  } while(continua);
  
  return 0;
}