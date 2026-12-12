#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define str(x) #x

static char * bitstr_h(int x){
  const size_t nbits = sizeof(int) * CHAR_BIT;
  const size_t len = nbits + (sizeof(int) -1) + 1; //< bits + dots + \0

  char *bs = (char *)malloc(len);
  if( bs == NULL){
    perror("malloc :");
    exit(EXIT_FAILURE);
  }
  bs[len-1] = 0;

  int idx = len-1;
  for(int i = 0; i < nbits; i++){
    if(i > 0 && i % CHAR_BIT == 0){
      bs[--idx] =' ';
    }
    bs[--idx] = (x & 0x1) == 1 ? '1' : '0';
    x >>=1;

  }
  return bs;
}

static char * bitstr(int x){
  char *bs = (char *)malloc(sizeof(int)*CHAR_BIT);
  if( bs == NULL){
    perror("malloc :");
    exit(EXIT_FAILURE);
  }
  memset(bs, 0, sizeof(int)*CHAR_BIT);

  int idx = CHAR_BIT * sizeof(int) - 1;
  while(idx >= 0){
    
   bs[idx] = (x & 0x1) == 1 ? '1' : '0';
   x = x >> 1;
   idx--;
  }
  return bs;

}


int main(int argc, char **argv){
  srandom(time(NULL));
  int x = rand();
  char * bs = bitstr(x);
  char * bs_h = bitstr_h(x);
  fprintf(stdout, "%s  ->  %d\n", bs, x);
  fprintf(stdout, "%s  ->  %d\n", bs_h, x);
  free(bs);
  return EXIT_SUCCESS;
}
