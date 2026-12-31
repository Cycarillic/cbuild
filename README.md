# cbuild
A C library for building C projects in C.
This library is inspired by Alexey Kutepov's No-build concept known as 'NOB'. It uses `gcc` as the backend for compilation. `cbuild` provides an easy and accessible interface for building and managing C projects. This library is entirely written in C.

# Core Components:
1. `compiler` - Stores the name of the compiler, eg-"gcc". ,
2. `source` - This stores the source files passed. 
3. `flags` - Stores the flags passes to the compiler.

# Example
The `implementation.c` is an example given with `cbuild` for building a file (in this case the one in test folder) using `cbuild`.

## Status
There are a lot of things left to be polished, and quite a lot of stuff is yet to be implemented. The API is a bit janky but it will be updated soon.

## NOTE
This software is provided 'as is', It is neither reliable nor production ready in its current state.
