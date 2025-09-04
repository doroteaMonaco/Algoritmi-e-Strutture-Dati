#include <stdio.h>
#include <stdlib.h>

typedef struct node *list;

typedef struct{
	int val;
	list next;
} node;

int main(void){
	
	list *v1, *v2;
	int n1, n2, num, start, i, j;
	
	v1 = (list*) calloc(n1, sizeof(list));
	v2 = (list*) calloc(n2, sizeof(list));
	
	scanf("%d", &num);
	scanf("%d", &start);
	
	splice(v1, v2, n1, n2, num, start);
	
	free(v1);
	free(v2);
	
	return 0;
}

void splice(list *v1, list *v2, int n1, int n2, int n, int s){
	
	int i;
	list tmp;
	
	for(i=0; i<s, v1->next!=NULL; i++, v1=v1->next);
	
	for(i=0; i<n, v2->next!=NULL; i++, v2=v2->next, v1=v1->next){
		tmp = (list) malloc(sizeof(node));
		tmp->val = v2->val;
		tmp->next = v1->next;
		v1->next = tmp;
	}
	
	stampa(v1, v2, n1, n2);
	
	free(tmp);
	
}