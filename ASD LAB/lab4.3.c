#include <stdio.h>
#include <stdlib.h>
#define N 4
#define nomeFile "easy_test_set.txt"


int disp_rpt(int pos, *int dispGemme, int *sol, int k, int prec){
	int i;
	
	if(pos >= k){
		if(check(sol, dispGemme, k){
			return 1;
		}
		return 0;
	}
	
	for(i=0; i<N; i++){
		sol[pos] = i;
		if(disp_rpt(pos+1, dispGemme, sol, k, pos){
			return 1;
		}
	}
	
	return 0;
}

int check(int *sol, int *dispGemme, int k){
	int i, usGemme[N] = {0};
	
	for(i=0; i<k; i++){
		usGemme[sol[i]]++;
		if(usGemme[sol[i]] > dispGemme[sol[i]]){
			return 0;
		}
		if(i != 0){
			if(((sol[i-1] == 0) || (sol[i-1] == 2)) && ((sol[i] != 0) || (sol[i] != 1))){
				return 0;
			}
			if(((sol[i-1] == 3) || (sol[i-1] == 1)) && ((sol[i] != 3) || (sol[i] != 2))){
				return 0;
			}
		}
		
	}
	return 1;
}


int main(void){
	
	int numeroTest, numeroGemme[N], dispGemme[N], *sol;
	char gemme[N] = {'Z','R', 'T', 'S'};
	FILE *fin = fopen(nomeFile, "r");
	int i, maxlung, j, k, bestlung;
	
	if(fin == NULL){
		exit(-1);
	}
	
	
	fscanf(fin, "%d", &numeroTest);
	for(i=0; i<numeroTest; i++){
		maxlung = 0;
		for(j=0; j<N; j++){
			fscanf(fin, "%d", &numeroGemme[i]);
			maxlung += numeroGemme[i];
		}
		
		sol = (int*) calloc(maxlung, sizeof(int));
		
		for(k=0; k<maxlung; k++){
			for(i=0; i<N; i++){
				dispGemme[i] = numeroGemme[i];
			}
			if(disp_rpt(0, dispGemme, N, sol, k, -1){
				bestlung = k;
			}
		}
		
		printf("La soluzione di lunghezza massima: %d", bestlung);
		
		for(i=0; i<bestlung; i++){
			printf("%d", gemme[sol[i]]);
		}
		printf("\n");
		
		free(sol);
	}
	
	fclose(fin);
	return 0;
}