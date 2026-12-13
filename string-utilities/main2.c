#include "mutil.h"

int
main(int argc, char **argv){

  char line[] = "all lowercase";
  printf("%s\n", supper(line));
  printf("%s\n", slower(line));
  return EXIT_SUCCESS;
}
