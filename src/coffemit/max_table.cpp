// build: ltcg /EHs-c- /O2
// The table of the relocations, by the key of their symbol (HashRelocInsert), and its start-up function.
#include "startup.h"
#include <new>

extern rwlock *global_symtab_lock;
struct tagRELOC_HASH;

// The original calls the iterator that constructs the elements. Without this it is inlined here.
#pragma inline_depth(0)

// @ 0x102560d0 exact
LockedAccess<tagRELOC_HASH *, global_symtab_lock> g_103e5fa0[1024];

// The compiler has more arrays of objects, of other sizes. One of them has to be here, or the link sees that the
// constructor iterator is always given the same values and stops passing them.
struct ArrayElement {
    ArrayElement();
    char pad[12];
};

void *MakeArray(void *memory, unsigned n)
{
    return ::new (memory) ArrayElement[n];
}
