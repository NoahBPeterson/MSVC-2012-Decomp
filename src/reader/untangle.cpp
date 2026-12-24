#include "tuple.h"
struct tagSYM { char field_0[0x18]; Tuple *definition; };
Tuple *SduMoveExpr(Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101a5670 forced 0,1,2,3,4,5,6,7,8,9,10,11,26,12,13,14,15,16,21,22,23,24,25/17,18,19,20; reg _count$1 edi; reg _defined$1 esi; reg _p$1 esi; reg _next$1 edx; reg _sym$1 eax; reg t280 ebx
int RdrUntangleExpressions(Tuple *instr, int &active, int &count)
{
    Tuple *src = instr->src;
    for (Tuple *p = instr->src; p; p = p->next) {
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
