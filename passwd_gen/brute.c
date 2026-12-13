#include <bits/time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

static char *passwd;

void
inc_guess(char *guess, size_t n){
  static int count;
  while(strcmp(guess, passwd) != 0){
    guess[0]++;
    for(size_t i = 0; i < n; i++){
      if(guess[i] > 'z' && i != n - 1 ){
        guess[i] = 'a';
        guess[i+1]+=1;
      }else{
        break;
      }
    }
  }
}



int
main(int argc, char **argv){


  passwd = argv[1];
  printf("\n");
  //passwd[strlen(passwd)] = 0;
  
  char *guess = calloc(strlen(passwd),sizeof(char));
  memset(guess, 'a', strlen(passwd));
  clockid_t clock;
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  time_t start = t.tv_nsec;
  srandom(time(NULL));
  inc_guess(guess, strlen(guess));

  clock_gettime(CLOCK_MONOTONIC, &t);
  time_t end = t.tv_nsec;
  double diff = difftime(end, start);
  fprintf(stdout, "completed in (ms): %.2lf \t raw (ns): %16.2lf", diff / 1000000.0, diff);

}
