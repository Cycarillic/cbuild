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



#ifndef CBUILD_H
#define CBUILD_H

#define COMMAND_LENGTH 1024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define GREEN "\033[32m"
#define RED   "\033[31m"
#define YELLOW "\033[33m"
#define WHITE "\033[0m"

typedef struct 
{
  char **flags;
  int numFlags;
  size_t sizeArr;
}Flags;

typedef struct 
{
  char **sources;
  int numSources;
  size_t sizeArr;
}Sources;

typedef struct 
{
 char *name;
}Compiler;


typedef struct 
{
  Compiler *c;
  Sources *s;
  Flags *f;
}Build;


typedef enum 
{
  LOG_INFO,
  LOG_IMPORTANT,
  
}CBUILD_LOGTYPES;


#ifdef CBUILD_IMPLEMENTATION

/*  Function for logging things to the terminal, *USE AFTER BUILDING!*
 *  See CBUILD_LOGTYPES [line ] for seeing the different logtypes 
 *  
 */
void cbuildLog(CBUILD_LOGTYPES type, const char *str)
{
  switch (type)
  {
    case LOG_INFO:
      printf("[%sLOG%s]: %s\n",GREEN, WHITE, str);
      break;
    case LOG_IMPORTANT:
      printf("[%sLOG%s]: %s\n",RED ,WHITE ,str);
      break;
  }
}


/* Create flag definitions */
/*
* Add flags to the build object; Uses dynamic allocation.
*/
/* Create build definition */
Build cbuildCreateBuildDef(Compiler c, Sources s, Flags f)
{
  Build b;
  b.c = &c;
  b.s = &s;
  b.f = &f;
  return b;
}

int cbuildInitFlags(Flags *f)
{
  if(!f) return -1;
  f->flags = NULL;
  f->sizeArr = 0;
  f->numFlags = 0;
  return 0;
}

//LEGACY FUNCTION: This function can be used to manually set the flags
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

int cbuildAddFlags(Build *b, const char *str)
{
  if(b->f->numFlags >= b->f->sizeArr)
  {
    int newSizeOfFlags = b->f->sizeArr * 2;
    char **tempFlags = realloc(b->f->flags, newSizeOfFlags * sizeof(*b->f->flags));
    if(!tempFlags) return -1;

    b->f->flags = tempFlags;
    b->s->sizeArr = newSizeOfFlags;
  }

  char *copyStr = malloc(strlen(str) + 1);
  if(!copyStr) return -1;
  memcpy(copyStr, str, strlen(str) + 1);

  b->f->flags[b->f->numFlags++] = copyStr;

  return 0;
}

/* Create source file definitions */
int cbuildInitSources(Sources *s)
{
  s->sources = NULL;
  s->sizeArr = 0;
  s->numSources = 0;
  return 0;
}

// LEGACY FUNCTION - Can be used to manually set flags;
Sources *cbuildSources(Sources *s, const char **srcSource, int num)
{
  s->sources = malloc(sizeof(char *) * num);
  if(s->sources == NULL) return NULL; 
  memcpy(s->sources, srcSource, num * sizeof(char *));
  s->numSources = num;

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

/*
 * Add source files to the build object; Uses dynamic allocation.
 */
int cbuildAddSource(Build *b, const char *str)
{
  if(b->s->numSources >= b->s->sizeArr)
  {
    int newSizeOfSources = b->s->sizeArr * 2;
    char **tempSources = realloc(b->s->sources, newSizeOfSources * sizeof(*b->s->sources));
    if(!tempSources) return -1;

    b->s->sources = tempSources;
    b->s->sizeArr = newSizeOfSources;
  }

  char *copyStr = malloc(strlen(str) + 1);
  if(!copyStr) return -1;
  memcpy(copyStr, str, strlen(str) + 1);

  b->s->sources[b->s->numSources++] = copyStr;

  return 0;
}

/* Setup Compiler */
/* Extremely rough function for now */
int cbuildSetCompiler(Build *b, const char *name)
{
  if(!b || !name || !b->c) return -1;
  if(!b->c->name)
  {
    cbuildLog(LOG_IMPORTANT, "Compiler name is not allocated, it will be allocated"0;
    b->c->name = malloc(strlen(name) + 1);
    if(!b->c->name)
    { 
      cbuildLog(LOG_IMPORTANT, "ALLOCATION FAILED");
      return -1;
    }
  }
  strcpy(b->c->name, name);
  return 0;
}


int cbuildInitAll(Flags *f, Sources *s)
{
  cbuildInitSources(s);
  cbuildInitFlags(f);
}

void cbuildAssignToBuild(Build *b, Flags *f, Sources *s)
{
  b->s = s;
  b->f = f;
}


/* Function for compiling build object 
 * 
 *
 */
int Compile(Build *b)
{
  char command[1024];
  char flagsStr[1024] = "";
  for(int i = 0;i < b->f->numFlags;i++)
  {
    strcat(flagsStr, b->f->flags[i]);
    strcat(flagsStr, " ");
  }


  //Source files 
  char srcFiles[1024] = "";
  for(int i = 0;i < b->s->numSources;i++)
  {
    strcat(srcFiles, b->s->sources[i]);
    strcat(srcFiles, " ");
  }

  snprintf(command, sizeof(command),"%s %s %s -o o.exe", b->c->name, flagsStr ,srcFiles);
  printf("[COMMAND]: %s %s %s\n ", YELLOW, command, WHITE);
  

  return system(command);
}


#endif
#endif
