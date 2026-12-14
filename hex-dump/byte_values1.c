#include <stdio.h>

int
main(void){

  unsigned char i = 0;
  while(1){
    printf("%#04x ", i);
    if(i == 255) break;
    i++;
  }

  return 0;
}
