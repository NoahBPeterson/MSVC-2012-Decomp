// The loop optimiser's phase drivers and the passes that rewrite induction
// variables in place. The offsets and the order of calls are read off the
// disassembly of 17.00.61030.
#include "loptint.h"
#include "accessors.h"

CHECKED_READ(field_1c)

// @ 0x1015bed0 forced 0,1,2,3,4,5,6,8,7; frame align pad
void LoptTerm(tagLOOP *)
{
    HshRemoveInductionVariables();
    tagSBVNEXTPOS pos;
    unsigned long key;
    for (key = SbvNextEx(tls_dd94, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos))
        SymKeyToSym(key)->field_3a &= 0xfff9;
    for (key = SbvNextEx(tls_dd8c, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->field_60 = 0;
        sym->field_5c = 0;
    }
    SbvFreeList(tls_dd8c);
    SbvFreeList(tls_dda4);
    SbvFreeList(tls_dd94);
    SbvFreeList(tls_dd98);
    SbvFreeList(tls_ddac);
    SbvFreeList(tls_ddb8);
    SbvFreeList(tls_dd9c);
    SbvFreeList(tls_dda0);
    SbvFreeList(tls_dda8);
    SbvFreeList(tls_ddb0);
    SbvFreeList(tls_ddb4);
    SbvFreeList(tls_ddbc);
    SbvFreeList((tagBV *)tls_dd90);
    GoptListTerm();
    if (tls_ddf8) {
        Tuple::Free((Tuple *)tls_ddf8);
        tls_ddf8 = 0;
    }
    LoptCalcTerm();
    LoptScratchTerm();
    tls_dde0 = 0;
}
