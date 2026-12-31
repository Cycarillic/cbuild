# cbuild
A C library for building C projects in C.
This library is inspired by Alexey Kutepov's No build idea known as 'NOB'. 
It uses `gcc` as the backend for compilation. As of now, there are three main components: 
1. `compiler` - Stores the name of the compiler, eg-"gcc". ,
2. `source` - This stores the source files names. 
3. `flags` - Stores the flags to be passes to the compiler.

The `implementation.c` is an example for building a file (in this case the one in test folder) using `cbuild`.

