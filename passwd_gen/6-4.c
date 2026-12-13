//This is the worst program I have ever written holy shit
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define PASSWD_LEN 20
#define NUM_UPPER   1
#define NUM_LOWER   6
#define NUM_SYMBOLS 2
#define NUM_NUM     1
#define P_NONE   UINT32_C(0)
#define P_UPPER  UINT32_C(1) << 0
#define P_LOWER  UINT32_C(1) << 1
#define P_SYMBOL UINT32_C(1) << 2
#define P_NUM    UINT32_C(1) << 3
#define early_exit do{\
  fprintf(stderr, "not sure what to do yet\n");\
  exit(1);\
}while(0);

static int passwd_len = PASSWD_LEN;
static const char *vocabulary[] = {
  "cat", "dog", "apple", "banana",
  "long", "tea", "juice", "poop", 
  "fat", "grumpy", "stinky", "short"
};
static int vocab_sz = 12;
typedef enum{
    LOWERS,
    UPPERS,
    SYMBOLS,
    DIGITS
}counts_index;

static void 
print_bits(int n, const int num){

  char out[num + 1];
  out[num] = 0;
  int i = num - 1;
  while(i >= 0){
    out[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  fprintf(stdout, "%-*.*s", num, num,out);
}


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
change_rand_nonalnum(char *c){
  char t = 0;
  while( !isdigit(t) && !issymbol(t) )
    t = (rand() % ( 0x7E - 0x20 )) + 0x20;
  *c = t;
}
void
change_rand_valid(char *c){
  char t = 0;
  while( !isdigit(t) && !issymbol(t) && !isalnum(t))
    t = (rand() % ( 0x7E - 0x20 )) + 0x20;
  *c = t;
}

void
init_gen_passwd(char *s, size_t n){
  int word_or_rand = 0;
  size_t i = 0;
  while(strlen(s) < n){
    const char *choice = vocabulary[rand() % vocab_sz];
    if(strlen(choice) + i < n && word_or_rand == 0){
      strcpy(s + i, choice);
      i+=strlen(choice);
      word_or_rand = 1;
    }else{
      change_rand_nonalnum(s+(i++));
      word_or_rand = 0;
    }
  }
}
void
gen_passwd(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    change_rand_nonalnum(s+i);
  }
}

void
change_num_to_loweralpha(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    if(isdigit(s[i])){
      s[i] = rand() % ('z' - 'a') + 'a';
      return;
    }
  }
}
void
change_loweralpha_to_symbol(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    if(isalpha(s[i]) && islower(s[i])){
      while(!issymbol(s[i]))
          change_rand_nonalnum(s+i);
      return;
    }
  }
}
void
change_loweralpha_to_num(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    if(isalpha(s[i]) && islower(s[i])){
      while(!isdigit(s[i]))
          change_rand_nonalnum(s+i);
      return;
    }
  }
}
void
change_symbol_to_loweralpha(char *s, size_t n){
  for(size_t i = 0; i < n; i++){
    if(issymbol(s[i])){
      s[i] = rand() % ('z' - 'a') + 'a';
      return;
    }
  }
}

void
uppercase_one(char *s, size_t n){
  while(1){
    int j = rand() % n;
    if(isalpha(s[j]) && islower(s[j])){
      s[j] = toupper(s[j]);
      return;
    }
  }
}
void
lowercase_one(char *s, size_t n){
  while(1){
    int i = rand() % n;
    if(isalpha(s[i]) && isupper(s[i])){
      s[i] = tolower(s[i]);
      return;
    }
  }
}
void
fix_plower(char *s, size_t n, uint32_t problems, int *counts){
    if((problems & P_UPPER) == 0 && counts[UPPERS] > NUM_UPPER)
      lowercase_one(s, n);
    else if((problems & P_NUM) == 0 && counts[DIGITS] > NUM_NUM)
      change_num_to_loweralpha(s,n);
    else if((problems & P_SYMBOL) == 0 && counts[SYMBOLS] > NUM_SYMBOLS)
      change_num_to_loweralpha(s,n);
    else
      change_rand_valid(s + rand() %n);

}
void
fix_pupper(char *s, size_t n, uint32_t problems, int  *counts){
    if((problems & P_LOWER) == 0 && counts[LOWERS] > NUM_LOWER)
      uppercase_one(s, n);
    else if((problems & P_NUM) == 0 && counts[DIGITS] > NUM_NUM)
      change_num_to_loweralpha(s,n);
    else if((problems & P_SYMBOL) == 0 && counts[SYMBOLS] > NUM_SYMBOLS)
      change_num_to_loweralpha(s,n);
    else
      change_rand_valid(s + rand() %n);
}
void
fix_psymbol(char *s, size_t n, uint32_t problems, int *counts){
    if((problems & P_LOWER) == 0 && counts[LOWERS] > NUM_LOWER)
      change_loweralpha_to_symbol(s, n);
    else if((problems & P_NUM) == 0 && counts[DIGITS] > NUM_NUM)
      change_num_to_loweralpha(s,n);
    if((problems & P_UPPER) == 0 && counts[UPPERS] > NUM_UPPER)
      change_num_to_loweralpha(s,n);
    else
      change_rand_valid(s + rand() %n);
}
void
fix_pnum(char *s, size_t n, uint32_t problems, int *counts){
    if((problems & P_LOWER) == 0 && counts[LOWERS] > NUM_LOWER)
      change_loweralpha_to_num(s, n);
    else if((problems & P_SYMBOL) == 0 && counts[SYMBOLS] > NUM_SYMBOLS)
      change_symbol_to_loweralpha(s,n);
    if((problems & P_UPPER) == 0 && counts[UPPERS] > NUM_UPPER)
      lowercase_one(s,n);
    else
      change_rand_valid(s + rand() %n);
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
  init_gen_passwd(passwd, passwd_len);
  if(passwd_len < NUM_LOWER + NUM_UPPER + NUM_NUM + NUM_SYMBOLS){
    fprintf(stderr, "password length too short");
    goto end;
  }
  
  goto loop;
end:
  free(passwd);
  return EXIT_SUCCESS;
  
loop:
  {
  uint32_t problems = 0;
  int lowers  = 0;
  int uppers  = 0;
  int symbols = 0;
  int digits  = 0;
  int counts[] ={
    lowers,
    uppers,
    symbols,
    digits
  };
    fprintf(stdout, "generated password: %s\t", passwd);

    if(!((counts[0] = count_if(passwd, passwd_len, islower))  >= NUM_LOWER  )){
      problems|= P_LOWER;
    }
    if(!((counts[1] = count_if(passwd, passwd_len, isupper))  >= NUM_UPPER  )){
      problems|= P_UPPER;
    }
    if(!((counts[2] = count_if(passwd, passwd_len, isdigit)) >= NUM_NUM    )){
      problems|= P_NUM;
    }
    if(!((counts[3] = count_if(passwd, passwd_len, issymbol)) >= NUM_SYMBOLS)){
      problems|= P_SYMBOL;
    }
  if(problems){
    fprintf(stdout, "failed\t");
    print_bits(problems, 4);
    for(int i = 0 ; i < 4; i ++){
      printf("\t%d", counts[i]);
    }
    //Fix one problem at a time then check agian
    if(problems & P_LOWER){
      fprintf(stdout, "plower");
      fix_plower(passwd, passwd_len, problems, counts);
    }
    else if(problems & P_UPPER){
      fix_pupper(passwd, passwd_len, problems, counts);
    }
    else if(problems & P_NUM){
      fprintf(stdout, "pnum");
      fix_pnum(passwd, passwd_len, problems, counts);
    }
    else if(problems & P_SYMBOL){
      fprintf(stdout, "psymbol");
      fix_psymbol(passwd, passwd_len, problems, counts);
    }
    //sleep(1);
    printf("\n");
    goto loop;
  }

  fprintf(stdout, "Successfully generated password: %s\n", passwd);
  goto end;
  }
}
