#include <stdio.h>
#include <stdlib.h>

typedef struct{
	int val;
	struct nodo_t *next;
	struct nodo_t *prec;
}nodo_t;

typedef struct{
	nodo_t *head;
	nodo_t *tail;
} list_t;

void insert(list_t *l, int chiave, int estremo){
	nodo_t *new;
	
	new = (nodo_t*) malloc(sizeof(nodo_t));
	new->val = chiave;
	new->next = NULL;
	new->prec = NULL;
	
	if(l->head == NULL){ 
		l->head = new;
		l->tail = new;
	}
	else if(estremo == 0){ //inserzione in testa
		new->next = l->head;
		l->head = new;
		l->head->prec = new;
	}
	else if(estremo == 1){ //inserzione in coda
		new->prec = l->tail;
		l->tail = new;
		l->tail->next = new;
	}
	
}

void display(list_t *l, int modo){
	nodo_t x;
	
	if(modo == 0){
		for(x=l->head; x!=NULL; x=x->next){
			printf("%d",x->val);
		}
	}
	else if(modo == 1){
		for(x=l->tail; x!=NULL; x=x->prec){
			printf("%d", x->val);
		}
	}
}