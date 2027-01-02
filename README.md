# cbuild
A C library for building C projects in C.
This library is inspired by Alexey Kutepov's No-build concept known as 'NOB'. It uses `gcc` as the backend for compilation. `cbuild` provides an easy and accessible interface for building and managing C projects. This library is entirely written in C.

# Core Components:
1. `compiler` - Stores the name of the compiler, eg-"gcc". ,
2. `source` - This stores the source files to be passed for buidling. 
3. `flags` - Stores the flags passes to the compiler while compiling.

# Example
The `implementation.c` is an example given with `cbuild` for building a file (in this case the one in test folder) using `cbuild`.

## Status
There are a lot of things left to be polished, and quite a lot of stuff is yet to be implemented.
I have given a small list of things that are to be implemented. Cross-System system is something I plan to implement to the system in the future. 
### TODO
1. Replace strcat() with snprintf(). - TODO
2. Add free'ing functions. - TODO
3. Making the Log system better. - TODO
4. Error handling. - TODO

## NOTE
This software is provided 'as is', It is neither reliable nor production ready in its current state.
