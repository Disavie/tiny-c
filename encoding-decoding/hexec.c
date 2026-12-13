#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


//%[argument$][flags][width][.precision][length modifier]conversion

char *target;

int
strip_target(void){
  static int i = 0;
  return target[i] == 0 ? EOF : target[i++];
}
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
  if(encode - decode == 0)
    fprintf(stderr, "bad options for encode and/or decode\n");

  if(optind != argc)
    target = argv[optind];

  int (*get_by_char)(void);
  if(target == NULL) get_by_char = getchar;
  else get_by_char = strip_target;

  int ch;
  int bytes_written;
  int i = 0;
  char buf[3] = {0};
  while((ch = get_by_char()) != EOF ){
    if(encode){
    fprintf(stdout, "%02x ", ch);
    if((++bytes_written % 16) == 0)
      fprintf(stdout, "\n");
    }else if (decode){
      if(isspace(ch)) continue;
      buf[i] = ch;
      i++;
      if(i == 2){
        fprintf(stdout, "%c", (char)strtol(buf, NULL, 16));
        i = 0;
      }
    }
  }

  return EXIT_SUCCESS;
}
