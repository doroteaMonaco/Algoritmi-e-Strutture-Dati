#include <stdio.h>
#include <stdlib.h>

int **malloc2dR(int *nr, int *nc, FILE *fp);
void malloc2dP(int ***matp, int *nr, int *nc, FILE *fp);
void separa(int **mat, int nr, int nc, int *w, int *nw, int *b, int *nb);
void stampa(int *v, int *nv);

int **malloc2dR(int *nr, int *nc, FILE *fp){
	int **mat;
	int i = 0, j = 0;
	
	mat = (int**) calloc(*nr, sizeof(int*));
	for(i=0; i<*nr; i++){
		mat[i] = (int*) calloc(*nc, sizeof(int));
		for(j=0; j<*nc; j++){
			fscanf(fp, "%d", &mat[i][j]);
		}
	}
	return mat;
}

void malloc2dP(int ***matp, int *nr, int *nc, FILE *fp){
	int **mat;
	int i = 0, j = 0;
	
	mat = (int**) calloc(*nr, sizeof(int*));
	for(i=0; i<*nr; i++){
		mat[i] = (int*) calloc(*nc, sizeof(int));
		for(j=0; j<*nc; j++){
			fscanf(fp, "%d", &mat[i][j]);
		}
	}
	
	*matp = mat;
}

void separa(int **mat, int nr, int nc, int **wb, int *nw, int **bb, int *nb){
	int sq, i = 0, j = 0, wcnt = 0, bcnt = 0, *w, *b;
	
	sq = nr*nc;
	*nw = sq/2;
	*nb = sq/2 + sq%2;
	
	*w = (int*) calloc(*nw, sizeof(int));
	*b = (int*) calloc(*nb, sizeof(int));
	
	for(i=0; i<nr; i++){
		for(j=0, j<nc; j++){
			if((i+j)%2 == 0){
				w[wcnt++] = mat[i][j];
			}
			else{
				b[bcnt++] = mat[i][j];
			}
		}
	}
	
	*wb = w;
	*bb = b;
	
}

void stampa(int *v, int nv){
	int i = 0;
	
	for(i=0; i<nv; i++){
		printf("%d", v[i]);
	}
	printf("\n");
}


int main(void){
	
	int nr, nc;
	int **mat;
	int *w, *b, *nw, *nb;
	
	FILE *fin = fopen("mat.txt", "r");
	if(fin == NULL){
		exit(-1);
	}
	
	fscanf(fp, "%d %d", &nr, &nc);
	
	mat = malloc2dR(&nr, &nc, fin);
	//malloc2dP(&mat, &nr, &nc, fp);
	
	separa(mat, nr, nc, &w, &b, &nw, &nb);
		
	printf("Celle bianche");
	stampa(w, nw);
	printf("Celle nere");
	stampa(b, nb);
	
	free(w);
	free(b);
	
	return 0;
}