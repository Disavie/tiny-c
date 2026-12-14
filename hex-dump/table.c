#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t
get_size_bits(const char *type){
  size_t sz = 0;
  if(strcmp(type, "char") == 0)
    sz = sizeof(char);
  else if(strcmp(type, "int") == 0)
    sz = sizeof(int);
  else if(strcmp(type, "long") == 0)
    sz = sizeof(long);
  else if(strcmp(type, "long long") == 0)
    sz = sizeof(long long);
  else if(strcmp(type, "double") == 0)
    sz = sizeof(double);
  else if(strcmp(type, "float") == 0)
    sz = sizeof(float);
  return sz*8;
}
int
get_longest_str(const char **strs, size_t n){
  int max_i = -1;
  size_t max_l = 0;
  for(size_t i = 0; i < n; i++){
    if(strlen(strs[i]) > max_l){
      max_l = strlen(strs[i]);
      max_i = i;
    }
  }
  return max_i;
}

int
main(int argc, char **argv){

  const char *datatype_names[] = {
    "char",
    "short",
    "int",
    "long",
    "long long"
  };
  size_t len = 5;
  int longest = get_longest_str(datatype_names, len);
  int longest_len = strlen(datatype_names[longest]);

  for(size_t i = 0; i < len; i++){
    printf("size of %-*.*s: %8ld\n", longest_len, longest_len, datatype_names[i], get_size_bits(i[datatype_names]));
  }

  return EXIT_SUCCESS;
}
