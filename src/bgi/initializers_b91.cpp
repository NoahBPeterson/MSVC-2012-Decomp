// build: /O2
// The rest of bgi.obj's global initialisers (the first half is in initializers_b90.cpp):
// the alignments of the two initializer segments, the module's AccessControlled
// globals, the hash table and the symbol list that BGIInit sets up. Neither the
// functions nor their globals have public names, so they carry their addresses.
#include "startup.h"

struct tagSYMBOL;
struct tagSYMLIST;
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct _tag_StringHashTable {
    unsigned size;                                     // BGIInit makes it 0x4a3
    char *buckets;                                     // +0x04
};

extern _tag_StringHashTable g_103e7994;
extern _tag_NSYMLIST g_103e7954;

// @ 0x10256fb0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7990(8);

// @ 0x10256fc0 exact
AccessControlled<long, ValidateNoWorkerWrite> g_103e7988;

// @ 0x10256fd0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e798c(0x10);

// @ 0x10256fe0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7980;

// @ 0x10256ff0 exact
void sub_10256ff0()
{
    g_103e7994 = _tag_StringHashTable();
}

// @ 0x10257000 exact
void sub_10257000()
{
    g_103e7954 = _tag_NSYMLIST();
}

// @ 0x10257020 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c;
