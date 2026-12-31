//Tanish Mhatre, 30-12-2026
/*
Implementation example for cbuild
builds the file 'main.c' in example folder.
Expected output: Hello World, and a warning;

*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cbuild.h"

int main()
{
  Flags f;
  f.num = 1;
  const char **flags = malloc(sizeof(char *) * f.num);  
  flags[0] = "-Wall";
  cbuildFlags(&f, flags, f.num);
  

  Sources s;
  int nSources = 1;
  const char **sources = malloc(sizeof(char *) * nSources);
  sources[0] = "test/main.c";
  cbuildSources(&s, sources, nSources);

  Compiler c;
  const char *name = malloc(sizeof(char *));
  name = "gcc";
  cbuildSetCompiler(&c, name, 3);


  Build b = cbuildCreateBuildDef(c,s,f);
  

  int err = Compile(&b);
  printf("Exit code = [%d] \n", err);
  return 0;
} 
