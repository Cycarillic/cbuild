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

typedef struct 
{
  const char **flags;
  int num;
}Flags;

typedef struct 
{
  const char **sources;
  int num;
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

Flags *cbuildFlags(Flags *f, const char **srcFlags, int num);

Sources *cbuildSources(Sources *s, const char **srcSource, int num);

Compiler *cbuildSetCompiler(Compiler *c, const char *name, int length);

Build cbuildCreateBuildDef(Compiler c, Sources s, Flags f);

int Compile(Build *b);

int cbuildGoRebuildUrSelf();

#endif
