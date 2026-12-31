// Lifetime of the Lopt calculation scratch tuples.
#include "tuple.h"
#include "context.h"

void __fastcall LoptCalcClear();

// @ 0x1015be90 exact
void __fastcall LoptCalcTerm()
{
    LoptCalcClear();
    Tuple::Free(tlsContext.calcBegin);
    Tuple::Free(tlsContext.calcList);
    tlsContext.calcBegin = 0;
    tlsContext.calcList = 0;
}

// @ 0x1015be10 forced reg t172 ecx; order 0 8 < 9
void __fastcall LoptScratchInit()
{
    tlsContext.tls_ddec = Tuple::MakeBlock();
    tlsContext.tls_ddf0 = Tuple::MakeBlock();
    tlsContext.tls_ddf0->prev = tlsContext.tls_ddec;
    tlsContext.tls_ddec->next = tlsContext.tls_ddf0;
}

// @ 0x1015be50 forced reg t172 ecx; order 0 8 < 9
void __fastcall LoptCalcInit()
{
    tlsContext.calcBegin = Tuple::MakeBlock();
    tlsContext.calcList = Tuple::MakeBlock();
    tlsContext.calcList->prev = tlsContext.calcBegin;
    tlsContext.calcBegin->next = tlsContext.calcList;
}
