#include "internal.h"
#include "context.h"

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

struct PasRecord {
    char field_0[0x34];
    PasRecord *next;
    tagPAS *symbols;
};

unsigned ItfGetSymNum(tagSYM *sym);
void FbvClrBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit);

static __forceinline void RemoveRecordSym(PasRecord *record, tagSYM *sym)
{
    tagPAS *prev = 0;
    for (tagPAS *entry = record->symbols; entry; entry = entry->next) {
        if (entry->sym == sym) {
            if (!prev)
                record->symbols = entry->next;
            else
                prev->next = entry->next;
            break;
        }
        prev = entry;
    }
}

// @ 0x101ccb70 exact
void __fastcall ItfRemoveSym(tagSYM *sym)
{
    if (!tlsContext.hasPas)
        return;

    for (unsigned pas = 1; pas < tlsContext.tls_ec48; ++pas) {
        tagPAS *prev = 0;
        for (tagPAS *entry = tlsContext.pasLists[pas]; entry; entry = entry->next) {
            if (entry->sym == sym) {
                FbvClrBit(tlsContext.pasSets[pas], ItfGetSymNum(sym));
                if (!prev)
                    tlsContext.pasLists[pas] = entry->next;
                else
                    prev->next = entry->next;
                break;
            }
            prev = entry;
        }
    }

    RemoveRecordSym(((PasRecord *&)tlsContext.tls_ec30), sym);
    RemoveRecordSym(((PasRecord *&)tlsContext.tls_ec34), sym);
    for (PasRecord *record = ((PasRecord *&)tlsContext.scopeSyms); record; record = record->next)
        RemoveRecordSym(record, sym);
    SbvTestAndClrBit(tlsContext.liveOutside, sym->number_int);
}
