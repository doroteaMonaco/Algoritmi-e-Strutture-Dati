#include <stdio.h>
#include <stdlib.h>


typedef struct{
	int nCanzoni;
	char **canzoni;
}amico;

amico *leggiFile(FILE *fin, int *na){
	
	int n, i, j; 
	amico *vet;
	
	fin = fopen("brani.txt", "r");
	if(fin == NULL){
		exit(-1);
	}
	
	*na = fscanf(fin, "%d", &n);
	
	vet = (int*) calloc(*na, sizeof(int));
	
	for(i=0; i<*na; i++){
		fscanf(fp, "%d", &vet[i].nCanzoni);
		vet[i].canzoni = (char*) calloc(vet[i].nCanzoni, sizeof(char));
		for(j=0; j<vet[i].nCanzoni; j++){
			fscanf(fin, "%s", vet[i].canzoni[j]);
		}
	}
	return vet;
	
}

void playlist(amico *a, int na){
	
	int *sol, count = 0;
	princMolt(0, a, sol, na, count);
	free(sol);
	
}

void princMolt(int pos, amico *a, int *sol, int na, int cnt){
	int i;
	
	if(pos >= na){
		for(i=0; i<na; i++){
			printf("Soluzione: %d", sol[i]);
		}
		return cnt +1;
	}
	
	for(i=0; i<a[pos].nCanzoni; i++){
		sol[pos] = a[pos].canzoni[i];
		cnt = princMolt(pos+1, a, sol, na, cnt);
	}
	
	return cnt;
}

void libera(amico *a, int na){
	int i;
	
	for(i=0; i<na; i++){
		free(a[i].canzoni);
	}
	free(a);
}


int main(void){
	
	FILE *fin;
	int nAmici;
	amico *a;
	
	a = leggiFile(fin, &nAmici);
	playlist(a, nAmici);
	libera(a, nAmici);
	
	return 0;
}
