#include <stdio.h>
#include <stdlib.h>

int main(void){
	char vocali[5] = {'A', 'E', 'I', 'O', 'U'};
	int N;
	int used[5] ={0, 0, 0, 0, 0};
	
	if(N < 5){
		exit(-1);
	}		
	
	vocali(vocali, N, used);
}

void vocali(char *voc, int N, int *used){
	char *sol;
	
	sol = (char*) calloc(N, sizeof(char));
	
	vocaliR(voc, sol, N, used, 0);
}

void vocaliR(char *voc, char *sol, int N, int *used, int pos){
	
	int i;
	
	if(pos >= N){
		if(check(used)){
			printf("%s", sol);
		}
	}
	
	for(i=0; i<5; i++){
		sol[pos] = voc[i];
		used[i]++;
		
		vocaliR(voc, sol, N, used, pos+1);
		used[i]--;
	}
}

int check(int *used){
	int i;
	
	for(i=0; i<5; i++){
		if(used[i] == 0){
			return 0;
		}
	}
	
	return 1;
}