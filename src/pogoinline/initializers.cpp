// A one-word global initialiser from pogoinline.obj: it clears the word it names. Neither the
// function nor the global has a public name, so both carry their addresses.
#include "startup.h"

struct tagBLOCKLIST;

// @ 0x10296020 exact
AccessControlled<tagBLOCKLIST *, ValidateNoWorkerWrite> g_103fa220;
