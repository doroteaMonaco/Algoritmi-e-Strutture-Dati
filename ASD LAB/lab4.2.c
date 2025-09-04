#include <stdio.h>
#include <stdlib.h>
#define LEN 50
#define NSCELTE 8

int stampaMenu(char *scelte[]);
link aggiungi(link h);
link carica(link h, char *nf);
anagrafica ricercaCodice(link head, char *c);
int checkVoid(anagrafica a);
void stampaItem(anagrafica a);
anagrafica elimina(link *h, char *c);
void scomponi(char *d, data_t data);
int compareData(data_t d1, data_t d2);
anagrafica eliminaDate(link *h, data_t d1, data_t d2);
void stampaAnagrafica(link h, char *file);
void freeAnagrafica(link h);
link newNode(anagrafica val, link next);
anagrafica leggiItem(FILE *fp);
link inserimentoOrdinato(link h);

typedef enum {false, true} bool;

typedef struct {
	int giorno;
	int mese;
	int anno;
} data_t;

typedef struct{
	char via[LEN];
	char citta[LEN];
	int cap;
} indirizzo_t;

typedef struct{
	char codice[LEN];
	char nome[LEN];
	char cognome[LEN];
	data_t dataNascita;
	indirizzo_t indirizzo;
} anagrafica;

typedef struct node *link;

struct node{
	Item val;
	link next;
} ;


int stampaMenu(char *scelte[]){
	int i, selezione;
	
	printf("MENU\n");
	for(i=0; i<NSCELTE; i++){
		printf("%d: %s\n", i, scelte[i]);
		scanf("%d", &selezione);
		return selezione;
	}
}

link newNode(anagrafica val, link next){
	link x = malloc(sizeof(*x));
	if(x == NULL){
		return NULL;
	}
	
	x->val = val;
	x->next = next;
	
	return x;
}

link aggiungi(link h){
	anagrafica a;
	
	printf("Codice, nome, cognome, data[gg/mm/aaaa], indirizzo[via, citta, cap]:");
	a = leggiItem(stdin);
	if(!checkVoid(a)){
		h = inserimentoOrdinato(h, a);
	}
	return h;
}

anagrafica leggiItem(FILE *fp){
	
	fp = fopen("anag1.txt", "r");
	anagrafica a;
	
	if(fscanf(fp, "%s %s %s %s %s %s %d", a.codice, a.nome, a.cognome, a.dataNascita, a.indirizzo.via, a.indirizzo.citta, &a.indirizzo.cap) == 7){
		scomponi(a.dataNascita, &a.dataNascita);
		return a;
	}
	return setVoid();
}

int checkVoid(anagrafica a){
	if(strlen(a.codice)==0){
		return 1;
	}
	return 0;
}

anagrafica setVoid(void){
	anagrafica a = {"","",""};
	return a;
}

void scomponi(char *d, data_t *data){
	sscanf(d, "%d/%d/%d", &data->giorno, &data->mese, &data->anno);
}

link inserimentoOrdinato(link h, anagrafica a){
	link p = NULL, x = NULL;
	
	if(h == NULL || compareData(h -> a.dataNascita, a.dataNascita) > 0){
		return newNode(a, h);
	}
	
	for(x=h->next, p=h; x!=null && compareData(a.dataNascita, x->a.dataNascita) > 0; p=x, x=x->next){
		p->next = newNode(a, x);
	}
	
	return h;
}

link carica(link h, char *nf){
	
	FILE *fp = fopen(nf, "r");
	anagrafica a;
	
	if(fp == NULL){
		exit(-1);
	}
	
	if(!checkVoid(a = leggiItem(fp))){
		h = inserimentoOrdinato(h, a);
	}
	
	fclose(fp);
	return h;
}

anagrafica ricercaCodice(link h, char *c){
	
	anagrafica a;
	link x;
	
	for(x=h; x!=NULL; x=x->next){
		if(strcmp(x->a.codice, c) == 0){
			return x->a;
		}
	}
	
	return setVoid();
}

void stampaItem(anagrafica a, FILE *fp){
	fprintf(fp, "%s %s %s %s", a.codice, a.nome, a.cognome, a.dataNascita);
	stampaIndirizzo(a.indirizzo, fp);
}

void stampaIndirizzo(indirizzo_t i, FILE *fp){
	fprintf(fp, "%s %s %d", i.via, i.citta, i.cap);
}

anagrafica elimina(link *h, char *c){
	link x, p;
	anagrafica a= setVoid();
	for(x=*h, p=NULL; x!=NULL; p=x, x=x->next){
		if(strcmp(x->val.codice, c) == 0){
			if(p == NULL){
				*h = x->next;
			}
			else{
				p->next = x->next;
			}
		}
		a = x->val;
		free(x);
		break;
	}
	
	return a;
}

anagrafica eliminaDate(link *h, data_t d1, data_t d2){
	link x, p;
	anagrafica a= setVoid();
	for(x=*h, p=NULL; x!=NULL && compareData(d2, x->val.dataNascita) >= 0; p=x, x=x->next){
		if(compareData(d1, x->val.dataNascita) <= 0){
			if(p == NULL){
				*h = x->next;
			}
			else{
				p->next = x->next;
			}
		}
		a = x->val;
		free(x);
		break;
	}
	
	return a;
}

void stampaAnagrafica(link h, char *nf){
	
	link x = NULL;
	
	for(x=h; x!=NULL; x=x->next){
		stampaItem(x->val, fp);
	}
}

void freeAnagrafica(link h){
	link x, t;
	
	for(x=h; x!=NULL; x=t){
		t = x->next;
		free(x);
	}
}

int main(void){
	
	char *scelte[] = {"Acquisizione da tastiera", "Acquisizione da file",
		"Ricerca per codice", "Cancellazione per codice", "Cancellazione per date",
		"Stampa su file della lista", "Stampa a video"};
		
	int selezione;
	anagrafica a;
	data_t d1, d2;
	link head = NULL;
	bool end = false;
	char nomefile[LEN], codice[LEN], data1[LEN], data2[LEN];
	
	
	do{
		selezione = stampaMenu(scelte);
		
		switch(selezione){
			
			case 0:
				end = true;
				break;
			
			case 1:
				head = aggiungi(head);
				break;
				
			case 2:
				printf("Inserisci il nome del file:");
				scanf("&s", nomefile);
				head = carica(head, nomefile);
				break;
			
			case 3:
				printf("Inserisci codice:");
				scanf("%s", codice);
				a = ricercaCodice(head, codice);
				if(!checkVoid(a)){
					stampaItem(a);
				}
				else{
					printf("Codice non trovato\n");
				}
				break;
			
			case 4:
				printf("Inserisci codice:");
				scanf("%s", codice);
				a = elimina(&head, codice);
				if(!checkVoid(a)){
					stampaItem(a);
				}
				else{
					printf("Codice non trovato\n");
				}
				break;
				
			case 5:
				printf("Inserisci la prima data:");
				scanf("%s", data1);
				printf("Inserisci la seconda data:");
				scanf("%s", data2);
				scomponi(data1, &d1);
				scomponi(data2, &d2);
				
				if(compareData(d1, d2) > 0){
					data_t tmp;
					tmp = d1;
					d1 = d2;
					d2 tmp;
				}
				
				do{
					a = eliminaDate(&head, d1, d2);
					if(!checkVoid(a)){
					stampaItem(a);
					}
					else{
						printf("Codice non trovato\n");
						break;
					}
				} while(true);
				
				break;
				
			case 6:
				printf("Inserisci il nome del file:");
				scanf("%s", &nomefile);
				stampaAnagrafica(head, nomefile);
				break;
				
			case 7:
				stampaAnagrafica(head, NULL);
				break;
			
			default:
				printf("Scelta non valida");
				break;
				
		}
	} while(!end);
	
	freeAnagrafica(head);
	head = NULL;
	return 0;
	
}

