#include <stdio.h>
#include <stdlib.h>

typedef struct node *link;

struct node{
	char val;
	link next;
};

link purgeList(link head1){
	link head2, tail2, x, s;
	int flag = 0;
	
	for(x=head1; x!=NULL; x=x->next){
		if(x->val == '('){
			flag = 1;
			if(head2 == NULL){
				head2 = addTail(NULL, x->val);
				tail2 = head2;
			}
			else{
				tail2 = addTail(tail2, x->val);
			}
		}
		else if(x->val == ')'){
			flag = 0;
			tail2 = addTail(tail2, x->val);
		}
		else if(flag == 1){
			tail2 = addTail(tail2, '*');
		}
		else{
			if(head2 == NULL){
				head2 = addTail(NULL, x->val);
				tail2 = head2;
			}
			else{
				tail2 = addTail(tail2, x->val);
			}
		}
	}
	
	return head2;
}

link addTail(link h, char c){
	link n = (link) malloc(sizeof(node));
	
	n->val = c;
	n->next = NULL;
	h->next = n;
	return n;
}