#include <stdio.h>
#include <stdlib.h>

int regexLen( char *rgx){
  int i = 0;
  while(rgx[i] != '\0'){
    i++;
  }
  return i+1;
}

char *cercaRegex(char *src, char *rgx){
  int lenSrc = 0, lenRegex = 0, i=0;

  lenSrc = strlen(src);
  lenRegex = regexLen(rgx);

  for(i=0; i<lenSrc-lenRegex; i++){
    if(cmpRegex(&src[i],rgx)){
      return &src[i];
    }
  }

  return NULL;
}

int cmpRegex(char *src, char *rgx){
  int i = 0, ir = 0, salta;

  for(i=ir=0; rgx[i] != '\0'; i++, ir+=salta){
    if(!rgxCmpChar(src[i],&rgx[ir],&salta)){
      return 0;
    }
  }
  return 1;
}

int rgxCmpChar(char c, char *rgx, int *nu){
  int res, n;

  switch(rgx[0]){
    case '.':
      res = 1;
      n = 1;
    break;

    case '\\':
      if(rgx[1]==islower(c) || rgx==isupper(c)){
        res = 1;
      }
      n = 2;
    break;

    case '[':

      res = 0;
      for(n=1; rgx[n]!=']'; n++){
        if(rgx[n]=='^'){
          res = 1;
        }
        else if(rgx[n]==c){
          res = !res;
        }
      }
      n++;
    break;

    default:
      n = 1;
      res = c == rgx[0];
  }

  *nu = n;
  return res;
}


int main(int argc, char **argv) {
  char *src, *regex, *exp;

  src = argv[1];
  regex = argv[2];
  int len, trovato = 0;

  len = regexLen(regex);
  printf("src: %s\n", src);
  printf("regex: %s\n, len: %d\n", regex, len);

  do{
    exp = cercaRegex(src, regex);

    if(exp){
      printf("%.*s\n",len, exp);
      src = exp + 1;
      trovato++;
    }
  }while(exp != NULL);

  printf("%d match trovati", trovato);
  return 0;
}