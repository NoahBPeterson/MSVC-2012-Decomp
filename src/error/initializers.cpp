// A one-word global initialiser from error.obj: the mutex that serialises diagnostics (sync.cpp).
// Neither the function nor the global has a public name, so both carry their addresses.
#include "startup.h"

// @ 0x10295360 exact
AccessControlled<void *, ValidateNoWorkerWrite> g_103f9890;
