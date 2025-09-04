#include <stdio.h>
#include <stdlib.h>
#define MAX 10

int main(void){
	
	char **matrice;
	int n = 4, m = 5;
	char *stringa;
	int i, j, count = 0;
	
	stringa = (char*) calloc(MAX, sizoef(char));
	
	matrice = (char**) calloc(n,sizeof(char*));
	for(i=0; i<n; i++){
		matrice[i] = (char*) calloc(m, sizeof(char));
	}
	
	count = conta(matrice, n, m, stringa);
	
	printf("La stringa %s compare %d volte", stringa, count);
	
	for(i=0; i<n; i++){
		free(matrice[i]);
	}
	
	free(matrice);
	free(stringa);
	return 0;
}

int conta(char **m, int n, int m, char *s){
	int i, j, k, count = 0;
	
	int l = strlen(s);
	
	for(i=0; i<n; i++){ //CONTROLLO RIGHE
		for(j=0; j<m; j++){
			for(k=0; k<l; k++){
				if(m[i][j] != s[k]){
					break;
				}
				if(k == l){
					count++;
				}
			}
		}
	}
	
	for(j=0; j<m; j++){ //CONTROLLO COLONNE 
		for(i=0; i<n; i++){
			for(k=0; k<l; k++){
				if(m[i][j] != s[k]){
					break;
				}
				if(k == l){
					count++;
				}
			}
		}
	}
	
	return count;
}