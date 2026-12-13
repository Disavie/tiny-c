#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#define PASSWD_LEN 20
#define NUM_UPPER   1
#define NUM_LOWER   6
#define NUM_SYMBOLS 2
#define NUM_NUM     1

static int passwd_len = PASSWD_LEN;

int
count_if(const char *s, size_t len, int (*cmp)(int val)){
  int count = 0;
  for(size_t i = 0; i < len; i++){
    count = cmp(s[i]) == 0 ? count : count + 1;
  }
  return count;
}

static int
issymbol(int c){
  static char valid_symbols[] = {
    '-', '_',
    '!', '@','#', '$', '%', '^', '&', '*',
  };
  static int vsl = sizeof(valid_symbols) / sizeof(valid_symbols[0]);
  for(int i = 0 ; i < vsl ; i++){
    if(c == valid_symbols[i])
      return 1;
  }
  return 0;
}

void
change_rand(char *c){
  *c = (rand() % ( 0x7E - 0x20 )) + 0x20;
}

void
gen_passwd(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    change_rand(s+i);
  }
}

int
main(int argc, char **argv){
  srand(time(NULL));

  const char *opts = "l:";
  int opt;
  while( (opt = getopt(argc, argv, opts)) != -1){
    if(opt == 'l'){
      passwd_len = atoi(optarg);
    }
  }
  char *passwd = calloc(passwd_len, sizeof(char));
  if(passwd_len < NUM_LOWER + NUM_UPPER + NUM_NUM + NUM_SYMBOLS){
    fprintf(stderr, "password length too short");
    goto end;
  }
  goto loop;
end:
  free(passwd);
  return EXIT_SUCCESS;
  
loop:
  while(1){
    gen_passwd(passwd, passwd_len);
    fprintf(stdout, "generated password: %s\t", passwd);

    //At least 6 lowercase
    //At least 1 uppercase
    //At least 1 number
    //At least 2 symbols
    if(!(count_if(passwd, passwd_len, islower)    >= NUM_LOWER)
      || !(count_if(passwd, passwd_len, isupper)  >= NUM_UPPER)
      || !(count_if(passwd, passwd_len, isdigit)  >= NUM_NUM  )
      || !(count_if(passwd, passwd_len, issymbol) >= NUM_SYMBOLS)
      ){
      fprintf(stdout, "failed\n");
      continue;
    }
    break;
  }
  fprintf(stdout, "Successfully generated password: %s\n", passwd);
goto end;
}
