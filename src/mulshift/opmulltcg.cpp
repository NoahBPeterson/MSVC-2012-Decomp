// build: ltcg
// Converts a multiply tuple into a shift-and-add sequence when one operand is constant.
#include "tuple.h"

int __fastcall MsIntConsiderMul(Tuple *t);
int __fastcall MsGenMulShift(Tuple *t);

// The real one exchanges the first two operands; the whole-program link sees that it leaves ecx (the tuple) alone.
__declspec(noinline) void __fastcall Tuple::SwapSrcs(Tuple *t)
{
    Tuple *first = t->src;
    t->src = first->next;
    first->next = t->src->next;
    t->src->next = first;
}

// @ 0x1004da60 forced 0,1,2,3,7,8,4,5,6
int __fastcall MsOpmul(Tuple *t)
{
    int res = 0x7fffffff;
    if (MsIntConsiderMul(t)) {
        Tuple *s1 = t->src;
        Tuple *s2 = s1->next;
        unsigned char k2 = s2->kind;
        if (k2 == 7 && s1->kind != 7) {
            res = MsGenMulShift(t);
        } else if (s1->kind == 7 && k2 != 7) {
            Tuple::SwapSrcs(t);
            res = MsGenMulShift(t);
        }
    }
    return res;
}
