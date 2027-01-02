// The PAS index of the pointer a source operand refers to.
#include "internal.h"

struct tagSYMBOL;

unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
unsigned __fastcall IndirPasAux(tagSYM *item, tagBV *bv, unsigned arg, tagBLOCK *block, int *out);

struct SymScopeForPas {
    int field_0;
    tagSYMBOL *field_4;
};

// @ 0x101a0750 forced 0,2,3,6,1,4,5
unsigned __fastcall ItfSrcPtrInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    if (t->kind == 3)
        return SSGetPASIndex(((SymScopeForPas *)t->sym->root)->field_4);
    if (t->kind == 2)
        return IndirPasAux(t->sym, bv, arg, block, 0);
    if (t->kind == 1)
        return IndirPasAux(t->sym, bv, arg, block, 0);
    return arg;
}
