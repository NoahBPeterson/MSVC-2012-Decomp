// Global initialisers from bgi.obj: the module's AccessControlled globals are
// cleared, its TupleType constants set, and the list of functions that need an
// initializer emptied. Except for BGIEnabled and BGIOptTable, neither the functions
// nor their globals have public names, so they carry their addresses.
#include "startup.h"

struct tagSYMBOL;
struct tagSYMLIST;
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};

extern _tag_NSYMLIST g_103e7964;

// @ 0x10256ee0 exact
AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;

// @ 0x10256ef0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7978;

// @ 0x10256f00 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7974;

// @ 0x10256f10 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e799c;

// @ 0x10256f20 exact
AccessControlled<int, ValidateNoWorkerWrite> BGIOptTable;

// @ 0x10256f30 exact
TupleType g_103e79ac(TY_SIGNED, 8);

// @ 0x10256f40 exact
TupleType g_103e79a0(TY_UNSIGNED, 4);

// @ 0x10256f50 exact
TupleType g_103e79a4(TY_UNSIGNED, 8);

// @ 0x10256f60 exact
TupleType g_103e79b0(TY_UNSIGNED, 1);

// @ 0x10256f70 exact
TupleType g_103e79a8(TY_VOID, 0);

// @ 0x10256f80 exact
void sub_10256f80()
{
    g_103e7964.count = 0;
    g_103e7964.head = 0;
    g_103e7964.tail = 0;
    g_103e7964.pool = 0;
}

// @ 0x10256fa0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7984;
