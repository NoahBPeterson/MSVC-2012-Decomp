// build: ltcg
// PogoMdExceptProbeLoc (pogomd.obj). The whole-program link knows that PogoIsLocalUnwind leaves ecx (its argument)
// alone, so t is still in ecx after the call. PogoIsLocalUnwind below is the real body (pogo/pogo.cpp, 0x10204b70).
#include "fleet/pogo_s020.h"

__declspec(noinline) int __fastcall PogoIsLocalUnwind(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 0x12) {
        if ((int)t->intrinNum == 0xb94)
            return 1;
    } else if (kind == 0xe) {
        tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
        if (info && info->type == POGO_PROBE_EXCEPT) {
            if (info->field_18[0] & 8)
                return 1;
        }
    }
    return 0;
}

// @ 0x1021d980 forced counts entry=1000 fill
Tuple *__fastcall PogoMdExceptProbeLoc(Tuple *t)
{
    return PogoIsLocalUnwind(t) ? t->prev : t;
}
