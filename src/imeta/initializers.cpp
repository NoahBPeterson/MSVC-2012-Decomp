// Variables of imeta.obj, and the start-up functions that set them. The holders are in shim_globals.cpp.
#include "startup.h"

struct HINSTANCE__;
struct IALink;

// @ 0x10295420 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f998c;

// @ 0x10295430 exact
AccessControlled<IALink *, ValidateNoWorkerWrite> g_103f9984;

// @ 0x10295440 exact
AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> g_103f9988;

// @ 0x10295450 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;

// @ 0x102954b0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9994;

// @ 0x102954c0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f9998;
