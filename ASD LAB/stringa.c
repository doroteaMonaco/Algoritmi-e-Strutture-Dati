#include <stdio.h>
#include <stdlib.h>
#define LEN 15

int main(void){
	int start = 10;
	int len = 5;
	
	char *str;
	
	str = (char*) calloc(LEN+1, sizeof(char));
	
	searchStr(str, &start, &len);
	
	free(str);
	return 0;
}

void searchStr(char *s, int *start, int *len){
	
	int i, index = 0, lenstr = 1, flag = 0;
	
	for(i=1; s[i]!='\0'; i++){
		if(s[i] == s[i-1]){
			lenstr++;
		}
		
		if(lenstr > *len){
			index = i - lenstr;
		}
		
		else{
			lenstr = 1;
		}
	}
	
	*start = index;
}