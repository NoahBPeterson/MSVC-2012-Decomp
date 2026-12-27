// build: ltcg
// Insert a symbol under its hash in the L2 name -> symbol table.
#include <string.h>
#include "mod.h"
#include "context.h"

// The original calls MscListNew and leaves its unused pool argument alone;
// the ltcg link drops that argument once it sees the body ignores it.
// noinline keeps the call the original makes (listnew.cpp has the definition
// this project uses for the instantiation itself).
template <class T> __declspec(noinline) T *MscListNew(int, T **free)
{
    T *node;
    if (free && *free) {
        node = *free;
        *free = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(4, sizeof(T));
    }
    return node;
}

template tagHASHBUCKET *MscListNew<tagHASHBUCKET>(int, tagHASHBUCKET **);

static unsigned nameBucket(unsigned long hash)
{
    return (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
}

// @ 0x101d7260 exact
void ModAddSsrInNameSymtab(tagSYMBOL *sym, unsigned long hash)
{
    if (ModDontMergeSymbol(sym))
        return;
    tagHASHBUCKET **freeList = &tlsContext.freeBuckets;
    tagHASHBUCKET *b = MscListNew<tagHASHBUCKET>(0, freeList);
    unsigned bucket = nameBucket(hash);
    b->symbol = sym;
    b->hash = hash;
    b->next = L2NameSymtab.buckets[bucket];
    L2NameSymtab.buckets[bucket] = b;
}
