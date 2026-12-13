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
  fprintf(stdout, "\033[1Aguess no. %-10d %s\n", ++count, guess);
  }
}


void *
print_time(void *none){
  time_t start = time(NULL);
  while(1){
    time_t c = time(NULL);
    fprintf(stdout,"\033[100;0Hpassword is %s \t time taken:%8ld(s)\r",passwd, c-start);
  }
  sleep(1);
  return NULL;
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
  time_t start = t.tv_sec;
  srandom(time(NULL));
  pthread_t timer_thread;
  pthread_create(&timer_thread, NULL, print_time, NULL);
  inc_guess(guess, strlen(guess));

  pthread_cancel(timer_thread);
  pthread_join(timer_thread, NULL);
  clock_gettime(CLOCK_MONOTONIC, &t);
  time_t end = t.tv_sec;
  double diff = difftime(end, start);
  fprintf(stdout, ":) completed in %f seconds", diff);

}
