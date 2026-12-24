// Global initialisers from bgi.obj: the module's AccessControlled globals are
// cleared, its TupleType constants set, and the list of functions that need an
// initializer emptied. Except for BGIEnabled and BGIOptTable, neither the functions
// nor their globals have public names, so they carry their addresses.
#include "tuple.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagSYMBOL;
struct tagSYMLIST;
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};

extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIOptTable;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7974, g_103e7978;   // the two initializer segments
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e799c;                       // BGIInit has run
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7984;
extern TupleType g_103e79ac, g_103e79a0, g_103e79a4, g_103e79b0, g_103e79a8;
extern _tag_NSYMLIST g_103e7964;

// @ 0x10256ee0 exact
void sub_10256ee0()
{
    BGIEnabled.value = 0;
}

// @ 0x10256ef0 exact
void sub_10256ef0()
{
    g_103e7978.value = 0;
}

// @ 0x10256f00 exact
void sub_10256f00()
{
    g_103e7974.value = 0;
}

// @ 0x10256f10 exact
void sub_10256f10()
{
    g_103e799c.value = 0;
}

// @ 0x10256f20 exact
void sub_10256f20()
{
    BGIOptTable.value = 0;
}

// @ 0x10256f30 exact
void sub_10256f30()
{
    g_103e79ac.bits = 0x1008;
}

// @ 0x10256f40 exact
void sub_10256f40()
{
    g_103e79a0.bits = 0x2004;
}

// @ 0x10256f50 exact
void sub_10256f50()
{
    g_103e79a4.bits = 0x2008;
}

// @ 0x10256f60 exact
void sub_10256f60()
{
    g_103e79b0.bits = 0x2001;
}

// @ 0x10256f70 exact
void sub_10256f70()
{
    g_103e79a8.bits = 0x8000;
}

// @ 0x10256f80 exact
void sub_10256f80()
{
    g_103e7964.count = 0;
    g_103e7964.head = 0;
    g_103e7964.tail = 0;
    g_103e7964.pool = 0;
}

// @ 0x10256fa0 exact
void sub_10256fa0()
{
    g_103e7984.value = 0;
}
