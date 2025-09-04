#include <stdio.h>
#include <stdlib.h>

int main(void){
	
	int r, c, **M, i , j;
	
	scanf("%d", &r);
	scanf("%d", &c);
	
	M = alloca(&r, &c);
	
	for(i=0; i<r; i++){
		for(j=0; j<c; j++){
			fscanf("%d", &M[i][j]);
		}
	}
	
	f(M, r, c);
	
	liberaMemoria(M, r);
	
	return 0;
}

int **alloca(int *r, int *c){
	
	int i, **mat;
	
	mat = (int**) calloc(*r, sizeof(int*));
	
	for(i=0; i<r; i++){
		mat[i] = (int*) calloc(*c, sizeof(int));
	}
	
	return mat;
	
}

void f(int **M, int r, int c){
	
	int i, j;
	float **M1
	
	M1 = (float**) calloc(*r, sizeof(float*));
	
	for(i=0; i<r; i++){
		M1[i] = (float*) calloc(*c, sizeof(float));
	}
	
	for(i=0; i<r; i++){
		for(j=0; j<c; j++){
			M1[i][j] = calcolaMedia(M, r, c, i, j);
		}
	}

	stampaMatrice(M1, r, c);
	liberaMemoria(M1, r, c);
	
}

float calcolaMedia(int **M, int r, int c, int i, int j){
	
	if(i == 0){
		if(j == 0){
			return (M[i][j] + M[i][j+1] + M[i+1][j] + M[i+1][j+1]) / 4;
		}
		else if(j == c - 1){
			return (M[i][j] + M[i][j-1] + M[i+1][j] + M[i+1][j-1]) / 4;
		}
		else{
			return (M[i][j] + M[i][j-1] + M[i][j+1] + M[i+1][j] + M[i+1][j+1] + M[i+1][j-1]) / 6;
		}
	}
	
	if(i == r - 1){
		if(j == 0){
			return (M[i][j] + M[i-1][j] + M[i-1][j+1] + M[i][j+1]) / 4;
		}
		else if(j == c - 1){
			return (M[i][j] + M[i][j-1] + M[i-1][j] + M[i-1][j-1]) / 4;
		}
		else{
			return (M[i][j] + M[i][j-1] + M[i][j+1] + M[i+1][j] + M[i+1][j+1] + M[i+1][j-1]) / 6;
		}
	}
	
	if(j == 0){
		if(i == 0){
			return (M[i][j] + M[i][j+1] + M[i+1][j] + M[i+1][j+1]) / 4;
		}
		else if(i = r - 1){
			return (M[i][j] + M[i-1][j] + M[i-1][j+1] + M[i][j+1]) / 4;
		}
		else{
			return (M[i][j] + M[i-1][j+1] + M[i+1][j+1] + M[i-1][j] + M[i][j+1] + M[i+1][j]) / 6;
		}
	}
	
	if(j == c - 1){
		if(i == 0){
			return (M[i][j] + M[i][j-1] + M[i+1][j] + M[i+1][j-1]) / 4;;
		}
		else if(i = r - 1){
			return (M[i][j] + M[i][j-1] + M[i-1][j] + M[i-1][j-1]) / 4;
		}
		else{
			return (M[i][j] + M[i][j-1] + M[i+1][j] + M[i-1][j] + M[i-1][j-1] + M[i+1][j-1]) / 6;
		}
	}
	
}

void liberaMemoria(int **M, int r){
	
	int i;
	
	for(i=0; i<r; i++){
		free(M[i]);
	}
	
	free(M);
}

void stampaMatrice(float **M1, int r, int c){
	int i, j;
	
	for(i=0; i<r; i++){
		for(j=0; j<c; j++){
			printf("%f", M1[i][j]);
		}
		printf("\n");
	}
}