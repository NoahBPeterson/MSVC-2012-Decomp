// Value numbers of indirect memory references in the common-subexpression table.
#include "internal.h"
#include "context.h"

struct CseEntry {
    unsigned char kind;
    tagSYM *sym;
    int field_8;
    int field_c;
};

unsigned __fastcall ItfCSEGetNextValNum();

// @ 0x1018b0d0 forced 0,1,2,6,7,9,10,11,12,3,4,8,5
unsigned __fastcall ItfCSEGetIndirVal(unsigned a, Tuple *t)
{
    for (unsigned i = 1; i < tlsContext.nextValue; i++) {
        if (tlsContext.valueTable[i].kind == 6) {
            if ((tagSYM *)a == tlsContext.valueTable[i].sym &&
                t->type.bits == ((Tuple *)tlsContext.valueTable[i].field_8)->type.bits)
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tlsContext.valueTable[n].kind = 6;
        tlsContext.valueTable[n].sym = (tagSYM *)a;
        tlsContext.valueTable[n].field_8 = (int)t;
    }
    return n;
}
