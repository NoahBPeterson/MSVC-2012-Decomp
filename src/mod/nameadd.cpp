// build: ltcg
// Insert a symbol under its hash in the L2 name -> symbol table.
#include <string.h>
#include "mod.h"

// The name-symtab free list, at TLS +0x44c. The single-file ltcg link puts
// 0x30 bytes of TLS data before this block, so the pad lands the free list
// at the original offset.
struct NameSymtabTls {
    char pad[0x41c];
    tagHASHBUCKET *freeList;                        // +0x44c
};
extern __declspec(thread) NameSymtabTls nameSymtabTls;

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
    tagHASHBUCKET **freeList = &nameSymtabTls.freeList;
    tagHASHBUCKET *b = MscListNew<tagHASHBUCKET>(0, freeList);
    unsigned bucket = nameBucket(hash);
    b->symbol = sym;
    b->hash = hash;
    b->next = L2NameSymtab.buckets[bucket];
    L2NameSymtab.buckets[bucket] = b;
}
