#include "ssa.h"
#include "symbol.h"

namespace PpSsaFoldMemOpEqNS {

bool __fastcall MatchPatternHelper(Tuple *, Tuple *, Tuple *&, Tuple *);

// @ 0x10185990 forced frame align pad
bool __fastcall MatchPattern2(Tuple *t1, Tuple *t2, Tuple *&out)
{
    Tuple *src = t1->src;
    Tuple *n = src->next;
    if (!n || (volatile unsigned char &)n->kind != 1)
        return false;
    tagSYM *r = n->reg;
    if (!r || r->kind != 1)
        return false;
    return MatchPatternHelper(src, t2, out, src->next);
}

}
