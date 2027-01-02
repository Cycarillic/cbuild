//Tanish Mhatre, 30-12-2026
/*
Implementation example for cbuild
builds the file 'main.c' in example folder.
Expected output: Hello World, and a warning;

*/
#define CBUILD_IMPLEMENTATION

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cbuild.h"

int main()
{
  Build b;

  Flags f;
  cbuildInitFlags(&f);
  b.f = &f;
  cbuildAddFlags(&b, "-Wall");

  Sources s;
  cbuildInitSources(&s); 
  b.s = &s;
  cbuildAddSource(&b, "test/main.c");

  Compiler c;
  c.name = NULL;
  b.c = &c;
  cbuildSetCompiler(&b, "gcc"); 

  Compile(&b);
  return 0;
} 
