// The L2 name -> symbol table and its free list.
#include "mod.h"
#include "context.h"

static unsigned nameBucket(unsigned long hash)
{
    return (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
}

// Remove `sym` from the table and return its bucket to the free list.
// @ 0x101d72e0 exact
void ModDeleteSsrInNameSymtab(tagSYMBOL *sym)
{
    unsigned hash = ModHashName(sym->name);
    unsigned bucket = nameBucket(hash);
    tagHASHBUCKET **link = &L2NameSymtab.buckets[bucket];
    tagHASHBUCKET *b = *link;
    for (;;) {
        if (!b)
            return;
        if (b->symbol == sym)
            break;
        link = &b->next;
        b = b->next;
    }
    *link = b->next;
    tagHASHBUCKET **freeList = &tlsContext.freeBuckets;
    b->next = *freeList;
    *freeList = b;
}
