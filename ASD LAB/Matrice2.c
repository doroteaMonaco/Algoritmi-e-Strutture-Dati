#include <stdio.h>
#include <stdlib.h>

int main(voi){
	int **M, r, c;
	
	scanf("%d", &r);
	scanf("%d", &c);
	
	M = alloca(&r, &c);
	
	for(i=0; i<r; i++){
		for(j=0; j<c; j++){
			fscanf("%d", &M[i][j]);
		}
	}
	
	minMaxDifferenza(M, r, c);
	
	liberaMemoria(M, r);
	
	return 0;
	
	
}

void minMaxDifferenza(int **M, int r, int c){
	
	int i = 0, j, diff, max = 0, min = 1, index = 0;
	
	for(j=0; j<c; j++){
		for(i=0; i<r-1; i++){
			if(abs(M[i][j] - [M[i+1][j]) >= max){
				max = abs(M[i][j] - [M[i+1][j]);
			}
		}
		
		if(max <= min){
			min = max;
			index = j;
		}
		
		max = 0;
	}
	
}

int abs(int a){
	if(a < 0){
		return a * (-1);
	}
	return a;
}

int **alloca(int *r, int *c){
	
	int i, **mat;
	
	mat = (int**) calloc(*r, sizeof(int*));
	
	for(i=0; i<r; i++){
		mat[i] = (int*) calloc(*c, sizeof(int));
	}
	
	return mat;
	
}
void liberaMemoria(int **M, int r){
	
	int i;
	
	for(i=0; i<r; i++){
		free(M[i]);
	}
	
	free(M);
}