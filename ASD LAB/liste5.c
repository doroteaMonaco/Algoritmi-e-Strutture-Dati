#include <string.h>
#include <stdlib.h>

typedef struct node *link,

typedef struct{
	int val;
	link next;
}node;

typedef struct{
	int N;
	link h;
}list;

void swap(list L, int k){
	link x, y;
	int i, temp;
	
	for(i=0, x=L->h; i<=k && x!=NULL; i++, x=x->next);
	for(i=0, y=L->h; i<N-k && y!=NULL; i++, y=y->next);
	
	temp = x->val;
	x->val = y->val;
	y->val = temp;
	
}