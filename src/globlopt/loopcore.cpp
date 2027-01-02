// The loop optimiser's phase drivers and the passes that rewrite induction
// variables in place. The offsets and the order of calls are read off the
// disassembly of 17.00.61030.
#include "loptint.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(field_1c)

// @ 0x1015bed0 forced 0,1,2,3,4,5,6,8,7; frame align pad
void LoptTerm(tagLOOP *)
{
    HshRemoveInductionVariables();
    tagSBVNEXTPOS pos;
    unsigned long key;
    for (key = SbvNextEx(tlsContext.inductionVariables, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos))
        SymKeyToSym(key)->flags_3a &= 0xfff9;
    for (key = SbvNextEx(tlsContext.tls_dd8c, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->list_60 = 0;
        sym->uses_5c_p = 0;
    }
    SbvFreeList(tlsContext.tls_dd8c);
    SbvFreeList(tlsContext.tls_dda4);
    SbvFreeList(tlsContext.inductionVariables);
    SbvFreeList(tlsContext.tls_dd98);
    SbvFreeList(tlsContext.tls_ddac);
    SbvFreeList(tlsContext.testSet);
    SbvFreeList(tlsContext.tls_dd9c);
    SbvFreeList(tlsContext.cantCopyProp);
    SbvFreeList(tlsContext.tls_dda8);
    SbvFreeList(tlsContext.tls_ddb0);
    SbvFreeList(tlsContext.tls_ddb4);
    SbvFreeList(tlsContext.tls_ddbc);
    SbvFreeList((tagBV *)((void *&)tlsContext.tls_dd90));
    GoptListTerm();
    if (((void *&)tlsContext.tls_ddf8)) {
        Tuple::Free((Tuple *)((void *&)tlsContext.tls_ddf8));
        tlsContext.tls_ddf8 = 0;
    }
    LoptCalcTerm();
    LoptScratchTerm();
    tlsContext.tls_dde0 = 0;
}
