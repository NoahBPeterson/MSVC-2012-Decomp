// Mirror the sources and destinations that reference indirect memory.
#include "lur.h"

Tuple *LurCorrespondingInstructionInBaseline(Tuple *, Tuple *);
void LurProcessIndirInterf(unsigned, Tuple *, Tuple *, Tuple *, Tuple *, tagLOOP *);
struct InterfTls { char field_0[0xec40]; int threshold; };
extern __declspec(thread) InterfTls tls_8;
extern __declspec(thread) int tls_ec48;

// @ 0x1008a5e0 open 88% regalloc: after block placement and the unused first interference argument, the first TLS lookup keeps edx live instead of reloading it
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
                InterfTls *state = &tls_8;
                __assume(state != 0);
                if (a->field_28 >= state->threshold)
                    LurProcessIndirInterf(a->field_28, a, b, t, corr, loop);
            }
        }
        b = corr->dst;
        for (Tuple *a = t->dst; a; b = b->next, a = a->next)
            if (a->kind == 6 && a->field_28 >= tls_ec48)
                LurProcessIndirInterf(a->field_28, a, b, t, corr, loop);
    }
}
