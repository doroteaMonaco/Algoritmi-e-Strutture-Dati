#include <stdio.h>
#include <stdlib.h>
#define N 5

int main(){
	int i, j, **mat;
	
	mat = (int**) calloc(N, sizeof(int*));
	for(i=0; i<N; i++){
		mat[i] = (int*) calloc(N, sizeof(int));
		for(j=0; j<N; j++){
			mat[i][j] = -1;
		}
	}
	
	riempiMatrice(mat, 0, 0, 0);
	
	for(i=0; i<N; i++){
		free(mat[i]);
	}
	free(mat);
	return 0;
}

void riempiMatrice(int **mat, int start_i, int start_j, int val){
	
	if(start_i == N || start_j == N || mat[i][j] == -1){
		return;
	}
	
	
	while(start_i < N && start_j < N){
		m[i][j] = val;
		i++;
		j++;
	}
	
	riempi(mat, start_i, start_j + 1, val + 1);
	riempi(mat, start_i + 1, start_j, val + 1);
}