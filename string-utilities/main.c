#include <assert.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "mutil.h"

char * slice(const char *s, size_t i1, size_t i2);
char * inserts(const char *s, const char *ins, size_t i);
int count_words(char *line);

static void 
print_bits(int n, int num){
  if(num < 1)
    num = sizeof(n) * 8;

  char out[num + 1];
  out[num] = 0;
  int i = num - 1;
  while(i >= 0){
    out[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  fprintf(stdout, "%-*.*s\n", num, num,out);
}

static void 
print_bitsf(int n, int num, const char *fmt, ...){
  if(num < 1)
    num = sizeof(n) * 8;

  char out[num + 1];
  out[num] = 0;
  int i = num - 1;
  while(i >= 0){
    out[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  fprintf(stdout, "%-*.*s", num, num,out);

  va_list ap;
  va_start(ap, fmt);
  vfprintf(stdout, fmt, ap);
  va_end(ap);
}

void
_wrapper_print_bits(void *n, void *num){
  print_bits(*(int *)n, *(int *)num);
}

void
for_each(void *arr, size_t size, size_t n, void(*op)(void *, void *), void *arg){
  for(size_t i = 0; i < n; i++){
    op((char *)arr+(size*i), arg);
  }
}
int 
bits(int n, char *dest, size_t num){

  int i = num - 1;
  while(i >= 0 && n != 0){
    dest[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  return num - i;
}

char *
cap_first_letter(char *buffer){
  char *start = buffer;
  char prev = -1;
  while(*buffer){
    if(isalpha(*buffer) && !isalpha(prev)){
      *buffer = *buffer & ~(UINT32_C(1) << 5);
    }
    prev = *buffer;
    buffer++;
  }
  return buffer = start;
}


int
main(int argc, char **argv){
  char carr[] = {'a','b','c'};
  char carr2[] = {'a','b','c',0};
 /*
  * this is UB because no null terminating char
  * printf("%s %ld\n", carr, strlen(carr));
  */
  /**/
  printf("%s %ld\n", carr2, strlen(carr2));
  char *empty_str = NULL;
  /* Also crashes since wtf does empty_str actually point  at?
   * Nothing!! And when we set it to null its UB since we derefrence a null pointer
  * printf("%ld\n", strlen(empty_str));
   */
  char *empty_str2 = calloc(1, sizeof(char));
  printf("%ld\n", strlen(empty_str2));

  char *empty_str3 = calloc(8, sizeof(char));
  printf("strlen %ld \t sizeof %ld\n", strlen(empty_str3), sizeof(empty_str3));
  char str1[] = "abcdefg";
  printf("strlen %ld \t sizeof %ld\n", strlen(str1), sizeof(str1));
  //^ This is fine since we know what it points at and its zeroed out
  
  
  char str2[20] = "abcdef";
  print_bitsf(0x2A, 16, "bits \n");
  printf("%s\t", str2);
  int print_amount = 8;
  for_each(str2, sizeof(char), sizeof(str2), _wrapper_print_bits, &print_amount);

  char bitstr[17] = {0};
  int written = bits(0xAB, bitstr, 16);
  printf("%.*s\n\n",  written, bitstr + (sizeof(bitstr) - written));


  print_bitsf('A', 8, "\n");
  print_bitsf('a', 8, "\n");
  print_bitsf(UINT32_C(1) << 5, 8, "\n");
  char line[] = "this is a no caps sentence. this is anothersentence with!Some problems,happening.";
  printf("%s\n", cap_first_letter(line));
  printf("%ld\n", sizeof(char *));


  char *s = slice(line, 0, 8);
  printf("%s\n", s);
  free(s);

  char *insertstr = inserts(line, str2, 28);
  assert(strlen(insertstr) == strlen(line) + strlen(str2));
  printf("%s strlen %ld\n", insertstr, strlen(insertstr));
  free(insertstr);


  char str3[] = "Well, this is another mess!";
  char str4[] = "fine";
  char *str5 = inserts(str3, str4, 22);
  printf("%s\n", str5);
  free(str5);

  s = "This is a sample string";
  printf("%s contains %d words\n", s, count_words(s));
  s = "This isn't a sample string";
  printf("%s contains %d words\n", s, count_words(s));
  printf("Hello\tHi\tHowdy\n");

  return EXIT_SUCCESS;
}


char *
slice(const char *s, size_t i1, size_t i2){
  if(i2 <= i1) return NULL;

  size_t dist = i2-i1;
  char *new = calloc(dist+1, sizeof(char));
  strncpy(new, s+i1, dist);
  //new[dist] = 0;
  return new;
}


char *
inserts(const char *s, const char *ins, size_t i){
  char *new = calloc(strlen(s) + strlen(ins) + 1, sizeof(char));
  strncpy(new, s, i);
  strncpy(new+i, ins, strlen(ins));
  strcpy(new+i+strlen(ins), s+i);
  return new;
}

int
count_words(char *line){
  char *start = line;
  char prev = -1;
  int c = 0;
  while(*line){
    if(isalpha(*line) && prev != '\'' && !isalpha(prev)){
      c++;
    }
    prev = *line;
    line++;
  }
  line = start;
  return c;
}
