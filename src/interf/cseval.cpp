// Value numbers of the common-subexpression table: one entry per address value.
#include "internal.h"
#include "context.h"

struct CseEntry {
    unsigned char kind;
    tagSYM *sym;
    int field_8;
    int field_c;
};

unsigned __fastcall ItfCSEGetNextValNum();
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);

// @ 0x101a9840 forced 0,1,2,4,5,7,8,9,3,6
unsigned __fastcall ItfCSEGetCodeAddrVal(tagSYMBOL *sym)
{
    for (unsigned i = 1; i < tlsContext.nextValue; i++) {
        if (tlsContext.valueTable[i].kind == 4) {
            if ((tagSYM *)sym == tlsContext.valueTable[i].sym)
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tlsContext.valueTable[n].kind = 4;
        tlsContext.valueTable[n].sym = (tagSYM *)sym;
    }
    return n;
}

// @ 0x10194e50 forced 0,1,2,5,6,8,9,10,3,4,7
unsigned __fastcall ItfCSEGetDataAddrVal(tagSYM *sym)
{
    for (unsigned i = 1; i < tlsContext.nextValue; i++) {
        if (tlsContext.valueTable[i].kind == 5) {
            if (!SymCmpSym(sym, tlsContext.valueTable[i].sym))
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tlsContext.valueTable[n].kind = 5;
        tlsContext.valueTable[n].sym = sym;
    }
    return n;
}
