// build: /O2
// The rest of bgi.obj's global initialisers (the first half is in initializers_b90.cpp):
// the alignments of the two initializer segments, the module's AccessControlled
// globals, the hash table and the symbol list that BGIInit sets up. Neither the
// functions nor their globals have public names, so they carry their addresses.
#include "startup.h"
#include "bgilists.h"

struct tagSYMBOL;
struct tagSYMLIST;

// @ 0x10256fb0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7990(8);

// @ 0x10256fc0 exact
AccessControlled<long, ValidateNoWorkerWrite> g_103e7988;

// @ 0x10256fd0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e798c(0x10);

// @ 0x10256fe0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7980;

// @ 0x10256ff0 exact
_tag_StringHashTable g_103e7994;

// @ 0x10257000 exact
_tag_NSYMLIST g_103e7954;

// @ 0x10257020 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c;
