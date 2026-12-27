// build: /O2
// The global initialisers from getflags.obj: the state of the flag reader. Neither the functions nor the globals have
// public names, so both carry their addresses. Compiled for speed: /O1 would store the zeros with a
// shorter "and", the original has a plain mov (and argument_buffer.cpp's "mov edx, 4" is code for speed too).
#include "startup.h"

typedef unsigned short WChar;

// @ 0x10295370 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9894;

// @ 0x102953a0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9898;
