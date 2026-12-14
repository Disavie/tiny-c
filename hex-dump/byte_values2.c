#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdio.h>
#define SIZE 1024

int
main(int argc, char **argv){

  if(argc == 1){
    fprintf(stderr, "no input file");
    exit(EXIT_SUCCESS);
  }

  int offset = 0;

  static int hex_width = 16 * (sizeof(char) * 2 + 1);
  long i = 0;
  FILE *fd = fopen(argv[1], "r");
  rewind(fd);
  int ch;

  while((ch = fgetc(fd)) != EOF){

    if((i) % 16 == 0){
      offset = i;
      printf("%#08lx\t",i);
    }
    printf("%0*.*x \033[s", (int)sizeof(char)*2 ,(int)sizeof(char)*2, ch);
    printf("\033[%dC%lc\033[u", hex_width, isgraph(ch)? ch : '-');

    if((i+1) % 16 == 0)
      printf("\n");
    i++;
  }
  int rc = ferror(fd);
  int feof_set = feof(fd);
  printf("\nerr %d feof %d\n", rc, feof_set);
  fclose(fd);

  return 0;
}
