#include <stdio.h>
#include <stdlib.h>

int main(void){
	int nS, nP;
	int *sale, *gruppi;
	
	sale = (int*) calloc(nS, sizeof(int));
	gruppi = (int*) calloc(nP, sizeof(int));
	
	solve(sale, gruppi, &nS, &nP);
	
	free(gruppi);
	free(sale);
	return 0;
}

void solve(int *S, int *P, int *nS, int *nP){
	int *sol, min = nS + 1;
	
	sol = (int*) calloc(&nP, sizeof(int));
	
	algoritmoEr(S, P, nS, nP, sol, 0, 0, &min);
}

void algoritmoEr(int *S, int *P, int nS, int nP, int *sol, int m, int pos, int *min){
	
	if(pos >= nP){
		if(ckeck(sol, nP, P, S, nS, &min)){
			return;
		}
	}
	
	for(i=0; i<m; i++){
		sol[pos] = i;
		algoritmoEr(S, P, nS, nP, sol, m, pos+1, &min);
	}
	
	sol[pos] = m;
	algoritmoEr(S, P, nS, nP, sol, m+1, pos+1, &min);
}

int check(int *sol, int nP, int *P, int *S, int nS, int *min){
	int *occ, countSale;
	
	occ = (int*) calloc(nS, sizeof(int));
	
	countSale = 0,
	
	for(i=0; i<nP; i++){
		occ[sol[i]] += P[i];
	}
	
	for(i=0; i<nS; i++){
		if(occ[i] > S[i]){
			return 0;
		}
		
		if(occ[i] > 0){
			countSale++;
		}
	}
	
	if(countSale < *min){
		*min = countSale;
	}
	
	return 1;
}