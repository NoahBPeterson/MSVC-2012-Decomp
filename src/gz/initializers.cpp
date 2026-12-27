// One-word global initialisers from gz.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
// The two zeroed ones are volatile here because /O1 clears an ordinary global with a shorter "and"; AccessControlled,
// the compiler's wrapper for its globals, has such a volatile member (globals/initializers.cpp).
#include "startup.h"

struct tagSYMBOL;

// @ 0x10257050 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e79bc;

// @ 0x10257060 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e79c0;

// @ 0x10257070 exact
TupleType g_103e79c4(TY_SIGNED, 1);

// @ 0x10257080 exact
TupleType g_103e79c8(TY_BLOCK, 1);

// @ 0x10257090 exact
TupleType g_103e79cc(TY_VOID, 0);
