// Finding register uses in a basic block.
#include "tuple.h"

// @ 0x101e75d0 exact
Tuple * __fastcall Tuple::FindRegUseBB(Tuple *t, tagSYM *sym, Tuple **out)
{
    *out = 0;
    for (Tuple *p = FindNextLabelOrInstrBB(t); p; p = FindNextLabelOrInstrBB(p)) {
        if (!(p->flags & TUPLE_IS_INSTR))
            return 0;
        Tuple *r = FindSrcRegInterf(p, sym);
        if (r) {
            *out = r;
            return p;
        }
    }
    return 0;
}
