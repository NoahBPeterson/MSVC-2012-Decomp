#include "tuple.h"
struct tagSYM { char field_0[0x18]; Tuple *definition; };
Tuple *SduMoveExpr(Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101a5670 open 94% regalloc: forcing t283 to ebx and lowering the priority of instr and active restores the 12-byte frame, but the source cursor test and spills still differ.
int RdrUntangleExpressions(Tuple *instr, int &active, int &count)
{
    Tuple *src = instr->src;
    for (Tuple *p = src; p; p = p->next) {
        unsigned mask = (1u << p->kind) & 6;
        __assume(mask <= 6);
        if (mask && p->sym->definition)
            --count;
    }
    Tuple *dst = instr->dst;
    int remaining = count;
    int defined = 0;
    for (; dst; dst = dst->next) {
        if (((1u << dst->kind) & 6) && dst->sym->definition) {
            ++count;
            defined = 1;
        }
    }
    if (!defined) {
        if (!active) {
            if (count > 0)
                active = 1;
        } else {
            if (instr->kind == 0x11) {
                Tuple *next = src->next;
                if (next && ((1u << next->kind) & 6)) {
                    tagSYM *sym = next->sym;
                    if (sym->definition) {
                        _ReadWriteBarrier();
                        SduMoveExpr(sym->definition);
                    }
                }
            } else
                SduMoveExpr(instr);
            if (!count)
                active = 0;
        }
    }
    return remaining;
}
