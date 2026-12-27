// One-word global initialisers from main.obj. The functions carry their addresses.
#include "startup.h"

class InterlockedBoolean {
    volatile long value;
public:
    InterlockedBoolean() { value = 0; }
};

struct HINSTANCE__;

// @ 0x102840f0 exact
InterlockedBoolean g_103e7fd8;

// @ 0x10284100 exact
AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> UIHandle;
