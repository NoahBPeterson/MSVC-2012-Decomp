// Mirror the sources and destinations that reference indirect memory.
#include "lur.h"

Tuple *LurCorrespondingInstructionInBaseline(Tuple *, Tuple *);
void LurProcessIndirInterf(unsigned, Tuple *, Tuple *, Tuple *, Tuple *, tagLOOP *);
struct InterfTls { char field_0[0xec40]; int threshold; };
extern __declspec(thread) InterfTls tls_8;
extern __declspec(thread) int tls_ec48;

// @ 0x1008a5e0 forced 0,18,19,1,2,5,6,11,7,10,12,17,13,16,3,4,8,9,14,15,20; frame align pad; conv ?LurProcessIndirInterf@@YIXIPAVTuple@@000PAUtagLOOP@@@Z dead=0
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *t, Tuple *baseline)
{
    for (;; t = t->next) {
        if (!t)
            return;
        Tuple *corr;
        if (baseline)
            corr = LurCorrespondingInstructionInBaseline(t, baseline);
        else {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            corr = (Tuple *)t->field_2c;
        }
        if (!corr)
            continue;
        Tuple *b = corr->src;
        for (Tuple *a = t->src; a; b = b->next, a = a->next) {
            if (a->kind == 6) {
                int offset = a->field_28;
                InterfTls *state = &tls_8;
                __assume(state != 0);
                if (offset >= state->threshold)
                    LurProcessIndirInterf(offset, a, b, t, corr, loop);
            }
        }
        b = corr->dst;
        for (Tuple *a = t->dst; a; b = b->next, a = a->next)
            if (a->kind == 6 && a->field_28 >= tls_ec48)
                LurProcessIndirInterf(a->field_28, a, b, t, corr, loop);
    }
}
