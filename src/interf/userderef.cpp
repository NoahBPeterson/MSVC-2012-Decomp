// User variables, the dereference symbol, and constant value numbers (interf.obj).
#include "fleet/tuple_s045.h"
#include "context.h"

// The symbol as this code reads it: kind byte at 8, a record at 0x38.
struct DerefInfo {
    char pad_0[0x10];
    void *field_10;
};
struct DerefSym {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x2f];
    DerefInfo *field_38;
};

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall ItfSetSymNum(tagSYM *sym, unsigned num);
int __fastcall GetUserVarsAux(tagSYM *sym, tagBV *bv, tagSYM **a, tagBV **b, int *out);
unsigned __fastcall ItfCSEGetNextValNum();

// LAYOUT: the original keeps the clearing of *found out of line (profile); this build keeps it inline.
// @ 0x10180e60 forced 0,2,3,6,1,4,5
int __fastcall GetUserVars(tagSYM *sym, tagBV *bv, tagSYM **a, tagBV **b, int *found)
{
    // The frame has two slots; the counter sits in the upper one.
    int slots[2];
    int &count = slots[1];
    count = 0;
    if (found)
        *found = 0;
    int r = GetUserVarsAux(sym, bv, a, b, &count);
    if (r != -1 && count == 1 && found)
        *found = 1;
    return r;
}

// @ 0x101a2650 exact
tagSYM *__fastcall NewDerefSym()
{
    DerefSym *sym = (DerefSym *)getmem(8, 0x64);
    sym->kind = 0xe;
    ItfSetSymNum((tagSYM *)sym, tlsContext.symCount++);
    sym->field_38 = (DerefInfo *)getmem(8, 0x14);
    sym->field_38->field_10 = getmem(8, 0x18);
    return (tagSYM *)sym;
}

struct CseEntry {
    unsigned char kind;
    char pad_1[3];
    Tuple *leaf;
    char pad_8[8];
};

// @ 0x1018ff20 exact
unsigned __fastcall ItfCSEGetConstVal(Tuple *leaf)
{
    for (unsigned i = 1; i < tlsContext.nextValue; i++) {
        if (tlsContext.valueTable[i].kind == 1 && !Tuple::CmpLeafs(leaf, tlsContext.valueTable[i].leaf))
            return i;
    }
    unsigned v = ItfCSEGetNextValNum();
    if (v) {
        tlsContext.valueTable[v].kind = 1;
        tlsContext.valueTable[v].leaf = leaf;
    }
    return v;
}
