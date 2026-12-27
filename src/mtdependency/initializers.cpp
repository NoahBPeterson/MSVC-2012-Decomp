// One-word global initialisers from mtdependency.obj: each clears the
// wrapped global it names. The function carries its address.
#include "startup.h"

class MTDependencyGraph;

// @ 0x102848e0 exact
AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
