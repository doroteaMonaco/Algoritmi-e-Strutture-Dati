#include <stdio.h>
#include <stdlib.h>
#define NGemme 4
#define nomefile "gemme.txt"


int ****alloca(int *numeroGemme, int in){
	
	int ****f;
	int i,j,k,p;
	
	f = (int ****) calloc(1 + numeroGemme[0], sizeof(int***));
	
	for(i=0; i<numeroGemme[0]; i++){
		f[i] = (int***) calloc(1 + numeroGemme[1], sizeof(int**));
		for(j=0; j<numeroGemme[1]; j++){
			f[i][j] = (int**) calloc(1 + numeroGemme[2], sizeof(int*));
			for(k=0; k<numeroGemme[2]; k++){
				f[i][j][k] = (int*) calloc(1 + numeroGemme[3], sizeof(int));
				for(p=0; p<numeroGemme[3]; p++){
					f[i][j][k][p] = in;
				}
			}
		}
	}
	
	return f;
	
}

int fZ(int ****Z, int ****T, int ****R, int ****S, int z, int t, int r, int s){
	int nextR, nextZ;
	
	if(z <= 0){
		return 0;
	}
	
	if(Z[z][t][r][s] == -1){
		return Z[z][t][r][s];
	}
	
	nextZ = fZ(Z, T, R, S, z-1, t, r, s);
	nextR = fR(Z, T, R, S, z-1, t, r, s);
	Z[z][t][r][s] = 1 + max(nextZ, nextR);
	return Z[z][t][r][s];
}

int fT(int ****Z, int ****T, int ****R, int ****S, int z, int t, int r, int s){
	int nextR, nextZ;
	
	if(t <= 0){
		return 0;
	}
	
	if(T[z][t][r][s] == -1){
		return T[z][t][r][s];
	}
	
	nextZ = fZ(Z, T, R, S, z, t-1, r, s);
	nextR = fR(Z, T, R, S, z, t-1, r, s);
	T[z][t][r][s] = 1 + max(nextZ, nextR);
	return T[z][t][r][s];
}

int fR(int ****Z, int ****T, int ****R, int ****S, int z, int t, int r, int s){
	int nextS, nextT;
	
	if(r <= 0){
		return 0;
	}
	
	if(R[z][t][r][s] == -1){
		return R[z][t][r][s];
	}
	
	nextS = fS(Z, T, R, S, z, t, r-1, s);
	nextT = fT(Z, T, R, S, z, t, r-1, s);
	R[z][t][r][s] = 1 + max(nextS, nextT);
	return R[z][t][r][s];
}

int fS(int ****Z, int ****T, int ****R, int ****S, int z, int t, int r, int s){
	int nextS, nextT;
	
	if(s <= 0){
		return 0;
	}
	
	if(S[z][t][r][s] == -1){
		return S[z][t][r][s];
	}
	
	nextS = fS(Z, T, R, S, z, t, r, s-1);
	nextT = fT(Z, T, R, S, z, t, r, s-1);
	S[z][t][r][s] = 1 + max(nextS, nextT);
	return S[z][t][r][s];
}


int max(int a, int b){
	if(a > b){
		return a;
	}
	return b;
}

void solve(int *numeroGemme, char *gemme, int maxlung){
	
	int maxZ, maxT, maxR, maxS, ris;
	int ****Z, ****T, ****R, ****S;
	int z = numeroGemme[0],t = numeroGemme[1],r = numeroGemme[2],s = numeroGemme[3];
	
	printf("Zaffiri %d, Topazi %d, Rubini %d, Smeraldi %d", z, t, r, s);
	
	Z = alloca(numeroGemme, -1);
	T = alloca(numeroGemme, -1);
	R = alloca(numeroGemme, -1);
	S = alloca(numeroGemme, -1);
	
	maxZ = fZ(Z, T, R, S, z, t, r, s);
	maxT = fZ(Z, T, R, S, z, t, r, s);
	maxR = fZ(Z, T, R, S, z, t, r, s);
	maxS = fZ(Z, T, R, S, z, t, r, s);
	
	ris = max(maxZ, max(maxR, max(maxT, maxS)));
	printf("Risultato: %d", ris);
	
}


int main(void){
	int ntest, numeroGemme[NGemme];
	char gemme[NGemme] = {"Z","T","S","R"};
	FILE *fp;
	int i,j;
	
	fp = fopen(nomefile, "r");
	if(fp == NULL){
		exit(-1);
	}
	
	fscanf(fp, "%d", &ntest);
	
	for(i=0; i<ntest; i++){
		maxlung = 0;
		for(j=0; j<NGemme; j++){
			fscanf(fp, "%d", &numeroGemme[j]);
			maxlung += numeroGemme[j];
		}
		printf("Massima lunghezza possibile: %d\n", maxlung);
		solve(numeroGemme, gemme, maxlung);
	}
	
	fclose(fp);
	return 0;
}