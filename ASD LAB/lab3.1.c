#include <stdio.h>
#include <stdlib.h>

int majorityR(int *a, int N, int l, int r){
	int resRight, resLeft, countRight, countLeft;
	
	resRight = majorityR(a, N, l, (l+r)/2);
	resLeft = majorityR(a, N, ((l+r)/2)+1, r);
	
	
}


int majority(int *a, int N){
	int l=0, r=N-1,res;
	
	res = majorityR(a, N, l, r);
	
	if(res == -1){
		printf("Non esiste un elemento maggioritario\n");
	}
	else{
		printf("Elemento maggioritario: %d\n", res);
	}
}
