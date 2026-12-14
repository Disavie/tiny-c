
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>

int
main(int argc, char **argv){
  setlocale(LC_ALL, "");
  wchar_t str[] = L"ΑΒΓΔΕΖΗΘΙΚΛΜΝΞΟΠΡΣΤΥΦΧΨΩ";

  FILE *fd = fopen("/tmp/ga.dump", "w+r");
  fwprintf(fd, str);
  fwprintf(fd, str);
  fwprintf(fd, str);
  rewind(fd);


  wchar_t buf[128] = {0};
  while(fgetws(buf, 128, fd)){
    wprintf(L"%ls", buf);
    memset(buf, 0, sizeof(buf));
  }

  fclose(fd);
  return EXIT_SUCCESS;
}
