#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>

int
main(int argc, char **argv){
  setlocale(LC_ALL, "");

#define BUFSZ 128
  wchar_t buf[BUFSZ] = {0};
  while(fgetws(buf, sizeof(buf), stdin)){
    if(buf[wcslen(buf)-1] == L'\n')
      buf[wcslen(buf)-1] = L'\0';
    wprintf(L"You typed %ls\n", buf);
    memset(buf, 0, sizeof(buf));
  }

  return EXIT_SUCCESS;
}
