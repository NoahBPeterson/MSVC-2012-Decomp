// Update the two access-mode sets for the PAS returned by the indirect operand walk.
#include "tuple.h"
#include "context.h"

unsigned __fastcall IndirPasAux(tagSYM *sym, tagBV *bv, unsigned index, tagBLOCK *block, int *created);
void __fastcall SbvSetBit(tagBV *bv, unsigned long index);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long index);
void __fastcall SbvClrBit(tagBV *bv, unsigned long index);

// @ 0x100d3830 forced shrinkwrap off
unsigned __fastcall IndirPas(Tuple *t, tagBV *bv, unsigned index, tagBLOCK *block)
{
    Tuple *source = t->src;
    int created = 0;
    int mode = t->field_28;
    t->field_28 = 0;
    unsigned pas = IndirPasAux(source->sym, bv, index, block, &created);
    if (created) {
        if (mode == 1)
            SbvSetBit(tlsContext.modeOne, pas);
        else if (mode == 2)
            SbvSetBit(tlsContext.modeTwo, pas);
    } else {
        tagBV *first = tlsContext.modeOne;
        if (SbvTestBit(first, pas) && mode != 1)
            SbvClrBit(first, pas);
        tagBV *second = tlsContext.modeTwo;
        if (SbvTestBit(second, pas) && mode != 2)
            SbvClrBit(second, pas);
    }
    return pas;
}
