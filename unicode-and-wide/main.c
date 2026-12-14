#include <mutil.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>

static wchar_t heart = 0x2665;

int
main(int argc, char **argv){
  char *l = setlocale(LC_ALL, "");
  wprintf(L"using locale: %s\n", l);


  for(long i = 0 ; i < 1024; i ++){
    wchar_t t = i;
    wprintf(L"%lc\t", t);
  }
  wchar_t l2[] = L"I x nala\n";
  l2[2] = heart;
  wprintf(L"%ls", l2);

  return EXIT_SUCCESS;
}
