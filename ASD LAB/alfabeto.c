#include <stdio.h>
#include <stdlib.h>
#define MAX 10

int main(void){
	
	char **string;
	int N = 7, ndisg = 0, i;
	
	string = (char*) calloc(N, sizeof(char));
	
	if(disg(string, N)){
		ndisg += 1;
	}
	
	printf("%d", ndisg);
	
	free(string);
	return 0;
}

int disgiunte(char **stringhe, int N){
	int i;
	int *sol = (int*) calloc(N, sizeof(int));
	
	for(i=N-1; i>=0; i--){
		if(disgiunteR(stringhe, N, i, 0, 0, sol){
			return 1;
		}
	}
	
	free(sol);
	return 0;
}

int disgiunteR(char **string, int N, int k, int pos, int start, int *sol){
	
	if(pos >= k){
		return check(string, N, sol, k);
	}
	
	for(i=start; i<N; i++){
		sol[pos] = i;
		if(disgiunteR(string, N, k, pos+1, start, sol)){
			return 1;
		}
	}
	
	return 0;
}

int check(char **string, int N, int *sol, int k){
	int i, j, alf = {0};
	
	for(i=0; i<k; i++){
		for(j=0; string[sol[i]][j] != '\0'; j++){
			alf[string[sol[i]][j] - 'A']++;
			if(alf[string[sol[i]][j] - 'A'] > 1){
				return 0;
			}
		}
	}
	
	return 1;
}