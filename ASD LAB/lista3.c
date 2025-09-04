#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXL 20


typedef struct node *link;

struct node{
	char *nome;
	char *cognome;
	link next;
};

int inserisciInOrdine(link *lista, char *cognome, char *nome){
	int i;
	link x, tmp, p;
	
	tmp = (link) malloc(sizeof(node));
	
	char *newNome, *newCognome;
	
	tmp->nome = (char*) calloc(MAXL, sizeof(char));
	tmp->cognome = (char*) calloc(MAXL, sizeof(char));
	tmp->next = NULL;
	
	strcpy(tmp->nome, nome);
	strcpy(tmp->cognome, cognome);
	
	for(x=*lista, p=NULL; x!=NULL && strcmp(tmp->cognome, x->cognome) >= 0; x=x->next, p=x);
	
	while(strcmp(tmp->cognome, x->cognome) == 0){
		if(strcmp(tmp->nome, x->nome) > 0){
			x = x->next;
		}
		else if(strcmp(tmp->nome, x->nome) == 0){
			return 0;
		}
	}
	
	tmp->next = x;
	if(p != NULL){
		p->next = tmp;
	}
	else{
		*lista = tmp;
	}
	
	return 1;
}