#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static char *target;
int strip_target(void);
int
main(int argc, char **argv){

  const char *opts = "ed";
  static int encode = 0;
  static int decode = 0;
  int opt;

  while((opt = getopt(argc, argv, opts)) != -1)
    switch(opt){
      case '?':
        perror("bad option");
        exit(1);
      case 'e':
        encode = 1;
        break;
      case 'd':
        decode = 1;
        break;
      default:
        ;
    }
  if(encode - decode == 0){
    fprintf(stderr, "bad options for encode and/or decode\n");
    exit(EXIT_FAILURE);
  }

  if(optind != argc)
    target = argv[optind];

  int (*get_by_char)(void);
  if(target == NULL) get_by_char = getchar;
  else get_by_char = strip_target;

  int ch; 
  while((ch = get_by_char()) != EOF ){
    if(isalnum(ch)){
      fputc(ch, stdout);
    }else switch(ch){
      case '.':
      case '-':
      case '_':
      case '*':
        fputc(ch, stdout);
        break;
      case ' ':
        fputc('+', stdout);
        break;
      default:
        fprintf(stdout, "%%%02x", ch);
    }
  }
  return EXIT_SUCCESS;
}

int
strip_target(void){
  static int i = 0;
  return target[i] == 0 ? EOF : target[i++];
}
