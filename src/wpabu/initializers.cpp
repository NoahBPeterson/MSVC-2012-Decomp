// One-word global initialisers from wpabu.obj. The address-named globals
// have no public names, so they carry their addresses; the wrapped global
// it names has a public name, and the functions carry their addresses.
#include "startup.h"

struct tagSYMLIST;

// @ 0x10295230 exact
TupleType g_103f9848(TY_SIGNED, 4);

// @ 0x10295240 exact
TupleType g_103f9854(TY_VECTOR_FLOAT, 32);

// @ 0x10295250 exact
TupleType g_103f9850(TY_VECTOR_DOUBLE, 32);

// @ 0x10295260 exact
TupleType g_103f984c(TY_VECTOR_INT, 32);

// @ 0x10295270 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
