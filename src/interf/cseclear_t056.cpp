// Discard cached indirect values that may be invalidated by a store or call.
#include "internal.h"
#include "context.h"

struct CseEntry {
    unsigned char kind;
    char pad_1[3];
    int field_4;
    Tuple *tuple;
    int field_c;
};

void ItfCSEClearSymValueInfo(tagSYM *, Tuple *, unsigned);
int ItfIsMemberOfPas(tagSYM *, unsigned);
int ItfPartialInterf(Tuple *, Tuple *);
unsigned char ItfIndirPasIsPtr(unsigned);
unsigned char ItfIndirPasIsFP(unsigned);

// @ 0x100e4ed0 forced 0,1,2,13,14,15,3,4,5,6,7,8,10,12,9~,11~; reg value eax; reg t279 eax
void __fastcall ItfCSEClearInfo(tagSYM *sym, Tuple *t, unsigned kind)
{
    ItfCSEClearSymValueInfo(sym, t, kind);
    for (unsigned i = 1; i < tlsContext.nextValue; ++i) {
        CseEntry *table = tlsContext.valueTable;
        if (table[i].kind == 6) {
            Tuple *value = table[i].tuple;
            if (sym) {
                if (!ItfIsMemberOfPas(sym, value->field_28))
                    continue;
                value = table[i].tuple;
            }
            if (t && !ItfPartialInterf(t, value))
                continue;
            if (ItfIndirPasIsPtr(table[i].tuple->field_28) && kind == 2)
                continue;
            if (ItfIndirPasIsFP(table[i].tuple->field_28) && kind == 1)
                continue;
            table[i].kind = 0;
        }
    }
}
