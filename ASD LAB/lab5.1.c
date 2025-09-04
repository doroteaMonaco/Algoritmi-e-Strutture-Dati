#include  <stdio.h>
#include <stdlib.h>


typedef struct{
	int inizio;
	int fine;
} attivita;

attivita *leggiFile(FILE *fp, int N){
	
	int i;
	attivita a, *vett;
	
	for(i=0; i<N; i++){
		if(fscanf(fp, "%d %d", &a.inizio, &a.fine) == 2){
			vett[i] = a;
		}
	}
	
	return vett;
}

void attSel(int *N, attivita *vett){
	
	int *sol, count = 0, *bestsol, durata = 0, i;
	
	sol = (int*) calloc(*N, sizeof(int));
	bestsol = (int*) calloc (*N, sizeof(int));
	
	attSelR(0, vett, sol, N, bestsol, 0, &durata);
	
	printf("Durata massima complessiva\n");
	for(i=0; i<N; i++){
		if(bestsol[i]){
			printf("%d %d", vett[i].inizio, vett[i].fine);
		}
		printf("\n");
	}
	
	free(sol);
	free(bestsol);
}

int attSelR(int pos, attività *vet, int *sol, int N, int *bestsol, int durataAttuale, int *bestDurata){
	int i;
	
	if(pos >= N){
		if(*bestDurata > durataAttuale){
			*bestDurata = durataAttuale;
			for(i=0; i<N; i++){
				bestsol[i] = sol[i];
			}
		}
	}
	
	sol[pos] = 0;
	attSelR(pos+1, vet, sol, N, bestsol, durataAttuale, bestDurata);
	if(!overlapA(N, vet, sol, pos){
		sol[pos] = 1;
		attSelR(pos+1, vet, sol, N, bestsol, durataAttuale + dA(vet[pos]), bestDurata);
	}
	
	return ;
}

int dA(attivita a){
	return a.fine - a.inizio;
}

int overlapA(int N, attivita *vet, int *sol, int pos){
	
	int i;
	
	for(i=0; i<N; i++){
		if(sol[i] != 0){
			if(vet[i].inizio < vet[pos].fine && vet[pos].inizio < vet[i].fine){
				return 1;
			}
		}
	}
	
	return 0;
}


int main(void){
	
	FILE *fp;
	attivita *vett;
	
	fp = fopen("att.txt", "r");
	
	if(fp == NULL){
		exit(-1);
	}
	
	fscanf(fp, "%d", &N);
	
	vett = (att*) calloc(N, sizeof(att));
	vett = leggiFile(fp, N);
	
	attSel(&N, *vett);
	
	free(vet)
	fclose(fp);
	return 0;
}