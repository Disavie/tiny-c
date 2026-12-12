#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv){
  char test[] = "BURGER POOP";
  for(int i = 0; i < strlen(test); i++){
    test[i] |= 0x20;
  }
  printf("%s\n",test);
  return 0;
}
