// Global initialisers from coff.obj. The functions carry their addresses.
#include "startup.h"

struct tagSYMBOL;

// @ 0x10255f10 exact
AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;

// @ 0x10255f20 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;
