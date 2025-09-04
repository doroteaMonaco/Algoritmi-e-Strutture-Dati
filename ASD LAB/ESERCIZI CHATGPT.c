#include <stdio.h>
#include <stdlib.h>

int main(void){
	//MI SECCA IMPLEMENTARLO
}

//ESERCIZIO 1

void percorsoMinimo(int **m, int i, int j, int N){
	
	int costo, costoBasso, costoDX;
	
	if(i == N - 1 && j == N - 1){
		costo = m[i][j];
	}
	else if(i == N - 1){
		costo = m[i][j] + percorsoMinimo(m, i, j+1, N);
	}
	else if(j == N - 1){
		costo = m[i][j] + percorsoMinimo(m, i+1, j, N);
	}
	else{
		costoBasso = percorsoMinimo(m, i+1, j, N);
		costoDX = percorsoMinimo(m, i, j+1, N);
		costo = m[i][j] + min(costoBasso, costoDX);
	}
	
	printf("Costo minimo: %d\n", costo);
}

int min(int a, int b){
	if(a < b) return a;
	return b;
}

//ESERCIZIO 2

int palindroma(char *string){
	
	int i, len;
	
	len = strlen(string);
	
	if(string == NULL){
		return 1;
	}
	else if(string[0] == string[len-1]){
		if(check(string, 0, len - 1, len)){
			return 1;
		}
	}
	return 0;	
}

int check(char *s, int i, int j, int len){
	
	if(i >= len && j < 0){
		return 0;
	}
	
	if(check(s, i+1, j-1, len)){
		return 1;
	}
}

//ESERCIZIO 3

int trovaMassimo(int *v, int N){
	int max_p;
	
	if(N == 1){
		return v[0];
	}
	else{
		max_p = trovaMassimo(v, N-1);
		if(max_p > v[N-1]){
			return max_p;
		}
		else{
			return v[N-1];
		}
	}
	
	return max;
}

//ESERCIZIO 4

int ricercaBinaria(int *v, int l, int r, int target){
	
	m = (l+r)/2;
	
	if(target < l || target >= r){
		return -1;
	}
	else if(v[m] == target){
		return m;
	}
	else if(v[m] > target){
		return ricercaBinaria(v, l, m-1, target);
	}
	else{
		return ricercaBinaria(v, m-1, r, target);
	}
}

//ESERCIZIO 5

int sommaMatrice(int **m, int i, int j){
	
	if((i < 0 || i >= N-1) && (j < 0 || j <= M-1)){
		return 0;
	}
	
	sommaMatrice(m, i+1, 0);
	return m[i][j] + sommaMatrice(m, i, j+1);
	
}

//ESERCIZIO 6

int ricercaPositivi(int *v, int i, int N){
	
	int count = 0;
	
	if(i >= N){
		return 0;
	}
	else if(v[i] > 0){
		count++;
	}
	
	index = ricercaPositivi(v, i+1, N);
	
	return count;
}

//ESERIZIO 7

typedef enum{TRUE, FALSE}leg;

leg trovaPercorso(int **m, int i, int j, int desti, int destj, int **visitato){
	
	if((i >= N && j >= N) || (i < 0 && j < 0)){
        return FALSE;
	}
	else if(i == desti && j == destj && m[i][j] == 1 && visitato[i][j] == FALSE){
		return TRUE;
	}
	
	visitato[i][j] = TRUE;
	
	if(trovaPercorso(m, i+1, j, desti, destj, visitato) || trovaPercorso(m, i-1, j, desti, destj, visitato)
	|| trovaPercorso(m, i, j+1, desti, destj, visitato) || trovaPercorso(m, i, j-1, desti, destj, visitato)){
	    return TRUE;
	}
	
	visitato[i][j] = FALSE;
	return FALSE;
}

//ESERCIZIO 8

int contaDuplicati(int *v, int i){
    int conta = 0;
	
    if(i < 0 || i >= N){
	    return 0;
	}
	else if(v[i] == v[i-1]){
	    conta++;
	}
	
	index = contaDuplicati(v, i+1);
	
	return conta;
}

//ESERCIZIO 13

typedef struct{
    char *sceltaA;
	char *sceltaB;
}coppia;

coppia mySum(int **A, int **B, int nA, int nB){

    int i, j, k;
	int *rA, *cA, *rB, *cB;
	char *scelta;
	coppia c;

	for(i=0; i<nA; i++){
	    for(j=0; j<nA; j++){
		    rA[j] += A[i][j];
			cA[j] += A[j][i];
		}
	}
	
	for(i=0; i<nB; i++){
	    for(j=0; j<nB; j++){
		    rB[j] += B[i][j];
			cB[j] += B[i][j];
		}
	}
	
	for(i=0; i<nA; i++){
	    for(j=0; j<nB; j++){
		    
		}
	}
	
	
	
	return c;
}