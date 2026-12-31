/*
 * cbuild - A C library for building C projects in C.
 * Inspired by Alexey Kutepov's (Tsoding on youtube) NoBuild project (NOB).
 * Copyright (c) 2026 Tanish Mhatre
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 *
 * Repository: https://github.com/Cycarillic/cbuild
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cbuild.h"


#define GREEN "\033[32m"
#define RED   "\033[31m"
#define YELLOW "\033[33m"
#define WHITE "\033[0m"



/*Create flag definitions*/
Flags *cbuildFlags(Flags *f, const char **srcFlags, int num)
{
  f->flags = malloc(sizeof(char *) * num);
  if(f->flags == NULL) return NULL;
  memcpy(f->flags, srcFlags, num * sizeof(char *));
  
  printf("Flags: [");
  printf("%s", GREEN);
  for(int i = 0;i < num;i++)
  {
    if(i == num - 1) printf("%s", f->flags[i]);
    else printf("%s, ", f->flags[i]);
    
  }
  printf("%s", WHITE);
  printf("]\n");
 return f;
}



/*Create source file definitions*/
Sources *cbuildSources(Sources *s, const char **srcSource, int num)
{
  s->sources = malloc(sizeof(char *) * num);
  if(s->sources == NULL) return NULL; 
  memcpy(s->sources, srcSource, num * sizeof(char *));
  s->num = num;

  printf("Sources: [");
  printf("%s",GREEN);
  for(int i = 0;i < num;i++)
  {
    if(i == num - 1) printf("%s", s->sources[i]);
    else printf("%s, ", s->sources[i]);
    
  }
  printf("%s", WHITE);
  printf("]\n");
  return s;
}

/*Setup Compiler*/
Compiler *cbuildSetCompiler(Compiler *c, const char *name, int length)
{
  c->name = malloc(sizeof(char *) * length);
  if(c->name == NULL) return NULL;
  memcpy(c->name, name, length * sizeof(char *));

  printf("Compiler definition: %s%s%s\n", GREEN, c->name, WHITE);
  return c;
}

/*Create build definition*/
Build cbuildCreateBuildDef(Compiler c, Sources s, Flags f)
{
  Build b;
  b.c = &c;
  b.s = &s;
  b.f = &f;
  return b;
}


/*Function for compiling*/
int Compile(Build *b)
{
  char command[1024];
  char flagsStr[1024];
  for(int i = 0;i < b->f->num;i++)
  {
    strcat(flagsStr, b->f->flags[i]);
    strcat(flagsStr, " ");
  }


  //Source files 
  char srcFiles[1024] = "";
  for(int i = 0;i < b->s->num;i++)
  {
    strcat(srcFiles, b->s->sources[i]);
    strcat(srcFiles, " ");
  }

  snprintf(command, sizeof(command),"%s %s %s -o o.exe", b->c->name, flagsStr ,srcFiles);
  printf("COMMAND: %s %s %s\n ", YELLOW, command, WHITE);
  

  return system(command);
}


int cbuildGoRebuildUrSelf()
{

}
