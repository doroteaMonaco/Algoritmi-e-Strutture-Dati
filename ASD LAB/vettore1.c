#include <stdio.h>
#include <stdlib.h>

int main(void){
	int *v, N, i, maxSomma = 0;
	
	printf("Inserisci la dimensione del vettore:");
	scanf("%d", &N);
	
	v = (int*) calloc(N, sizeof(int));
	
	for(i=0; i<N; i++){
		scanf("%d", &v[i]);
	}
	
	maxlung = sottVettP(v, N);
	
	printf("La somma massima dei sottovettori: %d\n", maxSomma);
	
	free(v);
	return 0;
}

int sottVettP(int *v, int N){
	
	int maxS, somma;
	int i, index_start, index_end;
	
	for(i=0; i<N; i++){
		somma = 0;
		while(v[i] >= 0 && i < N){
			somma += v[i];
			i++;
		}
		if(somma >= maxS){
			maxS = somma;
		}
	}
	
	return maxS;
}