#include <stdio.h>

int gdc(int a, int b);

int gdc(int a, int b){
  int tmp;
  
  if(b > a){
    tmp = a;
    a = b;
    b = tmp;
  }

  if(a % 2 == 0 && b % 2 == 0){
    return 2*gdc(a/2, b/2);
  }
  else if(a % 2 != 0 && b % 2 != 0){
    return gdc((a-b)/2, b);
  }
  else if(a % 2 != 0 && b % 2 == 0){
    return gdc(a, b/2);
  }
}
int main(void) {
  int a, b, result;

  printf("Inserisci un numero a: ");
  scanf("%d", &a);

  printf("Inserisci un numero b: ");
  scanf("%d", &b);

  result = gdc(a,b);

  printf("Il MCD è: %d", result);
}