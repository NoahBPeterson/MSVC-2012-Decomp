// Orders call-graph nodes by falling dynamic instruction count, then by the two tie-breaking fields.
#include "callgraph.h"
#pragma pack(push, 1)
#pragma pack(pop)
// @ 0x102174b0 exact
int __cdecl FCmpNodeDynInstr(const void *a, const void *b)
{
    if (a == b)
        return 0;
    tagCALLGRAPHNODE *p = *(tagCALLGRAPHNODE *const *)a;
    tagCALLGRAPHNODE *q = *(tagCALLGRAPHNODE *const *)b;
    __assume(p != 0);               // invented: keeps `p` a value of its own, which decides the registers of a and b
    FunctionProfile *y = q->profile;
    FunctionProfile *x = p->profile;
    if (x->dynInst > y->dynInst)
        return -1;
    if (x->dynInst < y->dynInst)
        return 1;
    if (x->field_5c < y->field_5c)
        return -1;
    if (x->field_5c > y->field_5c)
        return 1;
    if (x->field_68 < y->field_68)
        return -1;
    return x->field_68 > y->field_68;
}
