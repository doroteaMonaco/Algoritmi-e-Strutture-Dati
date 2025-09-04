//ESAME ALGORITMI 28/01/2020

//ESERCIZIO 1 (2 PNT)

#include <stdio.h>
#include <stdlib.h>

void inizializza(int *v, int N){
	
	int i, j;
	
	printf("Riempi il vettore con %d elementi");
	for(i=0; i<N; i++){
		scanf("%d", &v[i]);
	}
}

void costruisciMatrice(int **mat, int r, int c, int *v){
	
	int i, j = 0, k = 0;
	
	for(i=0; i<N; i++){
		if(v[i] % 2 != 0){
			if(v[i] > 0){
				v[i]--;
				mat[j][k] = v[i-1];
				k++;
				
				if(k >= c){
					k = 0;
					j++;
				}
			}
		}
	}
}

int main(void){
	int **mat, *v;
	int N = 14, r = 3, c = 5;
	 
	
	mat = (int**) calloc(r, sizeof(int*));
	v = (int*) calloc(N, sizeof(int));
	
	for(i=0; i<r; i++){
		mat[i] = (int*) calloc(c, sizeof(int));
	}
		
	
	inizializza(v, N);
	costruisciMatrice(vett, mat, N, r, c);
	liberaSpazioMat(mat, r, c, v);
	
	
	free(v);
	return 0;
	
	
}

//ESERCIZIO 3 (6 PNT)

void stampaSoluzione(int *bestsol, int N){
	int i;
	
	for(i=0; i<N; i++){
		printf("%d", bestsol[i]);
	}
}

void checksol(int *min, int N, int r, int *sol, int *val, int *bestsol){
	int sum = 0, tot = 0, i;
	
	for(i=0; i<N; i++){
		if(sol[i] > 0){
			sum += sol[i];
			tot += val[i]*sol[i];
		}
	}
	
	if(sum < *min && tot == r){
		*min = sum;
		for(i=0; i<N; i++){
			bestsol[i] = sol[i];
		}
	}
}

void restoR(int *val, int *disp, int N, int r, int *sol, int *bestsol, int pos, int *min){
	
	if(pos >= N){
		checksol(&min, N, r, sol, val, bestsol);
	}
	
	for(i=0; i<N; i++){
		restoR(val, disp, N, r, sol, bestsol, pos+1, min);
		sol[pos]++;
	}
	
	sol[pos] = 0;
}

void resto(int *val, int *disp, int N, int r){
	int *sol, *bestsol, min = 100;
	
	sol = (int*) calloc(N, sizeof(int));
	bestsol = (int*) calloc(N, sizeof(int));
	
	restoR(val, disp, N, r, sol, bestsol, 0, &min);
	stampaSoluzione(bestsol, N);
	
	free(sol);
	free(bestsol);
	
}

int main(void){
	
	int N, r, i;
	int *val, *disp;
	
	printf("Inserisci il numero di tipi di monete diverse: ");
	scanf("%d", &N);
	
	printf("Inserisci il resto: ");
	scanf("%d", &r);
	
	
	val = (int*) calloc(N, sizeof(int));
	disp = (int*) calloc(N, sizeof(int));
	
	for(i=0; i<N; i++){
		scanf("%d", &val[i]);
		scanf("%d", &disp[i]);
	}
	
	resto(val, disp, N, r);
	
	free(val);
	free(disp);
	return 0;
	
}

//PER ESERCIZIO 2 DEVO PRIMA STUDIARE ALBERI
