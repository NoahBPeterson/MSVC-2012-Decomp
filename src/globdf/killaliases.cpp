// Global data-flow: kill the expressions that are kept for the pas index of a symbol.
#include "symtab.h"
#include "context.h"

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                          // +4, the front end's symbol
    char pad_8[4];
    tagSYM *base;                               // +0xc
};

struct tagBV;
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);

// The body of SSGetPASIndex (src/p2symtab-accessors/attributes.cpp), inlined here: 0 for a symbol without an entry.
static __forceinline unsigned PasIndexOf(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = (*(FESYMMAP *)tlsContext.symbolMap).buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->pasIndex : 0;
}

// @ 0x1018f8a0 forced 0,1,3,4,6,2/5; frame align pad
void GdfKillAliasesSym(tagSYM *sym)
{
    tagBV *bv = tlsContext.tls_e294[PasIndexOf(sym->base->symbol)];
    SbvOr(tlsContext.killedInBlock, bv);
    SbvOr(tlsContext.tls_dd68, bv);
    SbvMinus(tlsContext.availableAtEnd, bv);
}
