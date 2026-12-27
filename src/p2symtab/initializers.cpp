// One-word global initialisers from p2symtab.obj: each clears the word it names. The functions
// have no public names and carry their addresses, as do five of the globals, whose types are
// therefore a guess; the other four have theirs.
#include "startup.h"

struct tagSYMINITLIST;

struct tagSYMKEYLIST;

// @ 0x10284bc0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea43c;

// @ 0x10284bd0 exact
AccessControlled<int, ValidateNoWorkerWrite> QuestionHasCorsig;

// @ 0x10284be0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea428;

// @ 0x10284bf0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea434;

// @ 0x10284c00 exact
AccessControlled<long, ValidateNoWorkerWrite> SsrTrailerOffset;

// @ 0x10284c10 exact
AccessControlled<tagSYMINITLIST *, ValidateNoWorkerWrite> g_103ea48c;

// @ 0x10284c20 exact
AccessControlled<tagSYMINITLIST *, ValidateNoWorkerWrite> g_103ea488;

// @ 0x10284c30 exact
AccessControlled<tagSYMKEYLIST *, ValidateNoWorkerAccess> SymKeyFreeList;

// @ 0x10284c40 exact
AccessControlled<int, ValidateNoWorkerWrite> WideAsmIL;
