// A one-word global initialiser from pogolayout.obj: it clears the word it names. Neither the
// function nor the global has a public name, so both carry their addresses.
#include "startup.h"

struct tagCOMPARC;

// @ 0x10296030 exact
AccessControlled<tagCOMPARC *, ValidateNoWorkerWrite> g_103fa224;
