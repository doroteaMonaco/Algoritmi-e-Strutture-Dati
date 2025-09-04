#include <stdio.h>
#include <stdlib.h>

typedef struct{
	int u;
	int v;
}arco;


arco *leggiFile(FILE *fin, int *N, int *E){
	arco *ar;
	
	int i;
	
	ar = (arco*) calloc(*E, sizeof(arco));
	
	for(i=0; i<*E; i++){
		ar[i] = fscanf(fin, "%d %d", &ar[i].u, &ar[i].v);
	}
	
	return ar;
}

void vertexCover(arco *vA, int N, int E){
	
	int *sol, count = 0;
	
	sol = (int*) calloc(*N, sizeof(int));
	count = powerset_disposizioni_ripetute(0, vA, E, sol, N, count);
	free(sol);
}

int powerset_disposizioni_ripetute(int pos, arco *vA, int E, int *sol, int N, int cnt){
	
	int i;
	
	if(pos >= N){
		if(check(sol, N, E, vA) == 1){
			printf("{");
			for(i=0; i<N; i++){
				if(sol[i] == 1){
					printf("%d", i);
				}
			}
			printf("}");
			return cnt + 1;
		}
	}
	
	sol[pos] = 0;
	cnt = powerset_disposizioni_ripetute(pos+1, vA, E, sol, N, cnt);
	sol[pos] = 1;
	cnt = powerset_disposizioni_ripetute(pos+1, vA, E, sol, N, cnt);
	
	return cnt;
}

int check(int *sol, int N, int E, arco *vA){
	int ok = 1, i;
	
	for(i=0; i<E; i++){
		if(sol[vA[i].u] == 0 && sol[vA[i].v] == 0){
			ok = 0;
		}
	}
	
	return ok;
}

int main(void){
	
	arco *vetArchi;
	int N, E;
	FILE *fin;
	
	fin = fopen("grafo.txt", "r");
	fscanf(fin, "%d %d", &N, &E);
	
	vetArchi = leggiFile(fin, &N, &E);
	vertexCover(vetArchi, &N, E);
	
	free(vetArchi);
	
	return 0;
}
