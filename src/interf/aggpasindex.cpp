// Reuse an aggregate points-at set with the same kind and members, or number a new one.
#include "context.h"
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];
char *__fastcall getmem(unsigned pool, unsigned size);

struct Aggregate {
    Aggregate *next;
    unsigned index;
    tagBV *members;
    int kind;
    int field_10;
};
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);

// @ 0x100b8b10 forced 0,1,2,3,8,4,5,6,9,12,10,7,11; counts entry=1000 fill; speed off; shrinkwrap off; reg t292 ecx; reg t293 eax
unsigned __fastcall ItfGenAggregatePasIndex(tagBV *bv, int kind, int *out)
{
    for (Aggregate *p = tlsContext.aggregates; p; p = p->next) {
        if (kind == p->kind && SbvCmp(p->members, bv)) {
            // Read the index before clearing the output indicator.
            unsigned index = p->index;
            *out = 0;
            return index;
        }
    }
    if (++((unsigned &)tlsContext.tls_ece4) == 0x100)
        tlsContext.leafPasMerge = 0;
    *out = 1;
    Aggregate *entry = (Aggregate *)getmem(0, sizeof(Aggregate));
    entry->index = tlsContext.tls_ec48;
    ++tlsContext.tls_ec48;
    entry->members = bv;
    entry->kind = kind;
    entry->next = tlsContext.aggregates;
    tlsContext.aggregates = entry;

    unsigned bit = entry->index;
    tagSBV *node = SbvGetOrAddNode(tlsContext.tls_ecdc, bit);
    bit &= 63;
    node->low |= (unsigned)BIT_masks[bit];
    node->high |= g_100013b4[bit * 2];
    return entry->index;
}
