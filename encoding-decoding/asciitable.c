#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv){
//           %[argument$][flags][width][.precision][length modifier]conversion

  for(int j = 0; j <= INT8_MAX/4; j++){
    int i = j;
    int c = i;
    if(c < 32) c = '-';
    fprintf(stdout,"%5d%#5o%#5x%5c |", i,i,i,c);
    i+=32; c = i;  if(c < 32) c = '-';
    fprintf(stdout,"%5d%#5o%#5x%5c |", i,i,i,c);
    i+=32; c = i;  if(c < 32) c = '-';
    fprintf(stdout,"%5d%#5o%#5x%5c |", i,i,i,c);
    i+=32; c = i;  if(c < 32) c = '-';
    fprintf(stdout,"%5d%#5o%#5x%5c |", i,i,i,c);
    fprintf(stdout, "\n");

    
  }
  return EXIT_SUCCESS;
}
