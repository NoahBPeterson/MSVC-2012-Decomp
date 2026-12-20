// Whether a use move can be deleted, SSA peepholes.
#include "peeps.h"

extern int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x10081420 open 93% schedule: original keeps the dst kind byte read twice (cmp [ebx+0xc],1 then a fresh mov cl) with the sym-kind recheck as a cold block, and reserves two stack slots; the build reuses cl for the constant 1, keeps one slot, and rotates the a==b loop test to the loop bottom
int __fastcall PpCanDeleteUseMov(Tuple *a, Tuple *b)
{
    Tuple *d = b->dst;
    if (d->kind == KIND_REG && d->reg && d->reg->byte_8 == 1 && ((tagSYM *)d->sym)->byte_8 == 1)
        return 0;
    if (!(((1u << d->kind) & 6) && ((tagSYM *)d->sym)->byte_8 == 3)) {
        if ((unsigned short)(a->type.bits ^ b->type.bits) & 0xfff)
            return 0;
    }
    for (;;) {
        if (a == b)
            return 1;
        if (!(a->flags & TUPLE_IS_INSTR))
            return 0;
        for (Tuple *s = a->src; s; s = s->next) {
            if (ItfPartialInterf(d, s))
                return 0;
        }
        for (Tuple *s = a->dst; s; s = s->next) {
            if (ItfPartialInterf(d, s))
                return 0;
        }
        a = a->next;
    }
}
