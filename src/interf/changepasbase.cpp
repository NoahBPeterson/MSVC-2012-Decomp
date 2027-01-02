// Replace every occurrence of a symbol in the PAS equivalence lists.
#include "internal.h"
#include "context.h"

struct PasIndexEntry {
    PasIndexEntry *next;
    tagSYM *sym;
};

struct PasRecord {
    char field_0[0x34];
    PasRecord *next;
    PasIndexEntry *symbols;
};

unsigned char __fastcall SbvTestAndClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

static __forceinline void ReplaceSym(PasIndexEntry *list, tagSYM *oldSym, tagSYM *newSym)
{
    for (; list; list = list->next) {
        if (list->sym == oldSym)
            list->sym = newSym;
    }
}

// @ 0x10180440 forced 0,28,1,2,6,7,8,12,9,11,3,5,13,17,14,16,18,24,25,26,27,19,23,20,22,4,10,15,21; shrinkwrap off
void __fastcall ItfChangePasSymEquivBase(tagSYM *oldSym, tagSYM *newSym)
{
    if (!tlsContext.hasPas)
        return;
    for (unsigned i = 1; i < tlsContext.tls_ec48; ++i)
        ReplaceSym(((PasIndexEntry **&)tlsContext.pasLists)[i], oldSym, newSym);
    ReplaceSym(((PasRecord *)tlsContext.tls_ec30)->symbols, oldSym, newSym);
    ReplaceSym(((PasRecord *)tlsContext.tls_ec34)->symbols, oldSym, newSym);
    for (PasRecord *record = ((PasRecord *&)tlsContext.scopeSyms); record; record = record->next)
        ReplaceSym(record->symbols, oldSym, newSym);
    if (SbvTestAndClrBit(tlsContext.liveOutside, oldSym->number_int))
        SbvSetBit(tlsContext.liveOutside, (unsigned long)newSym->number_int);
}
