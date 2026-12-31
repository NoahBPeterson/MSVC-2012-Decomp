// build: ltcg /O2
// MscVolatileCleanup: a tuple that touches volatile memory on one side only has to show it on the other side too:
// volatilize it, or drop the volatile alias sets that have no volatile operand left.
#include "tuple.h"
struct tagSYM;
enum { };

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct Graph {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    Graph *graph;
};

// The caller keeps `instr` in ecx over this call, so the body stands here as in tuple/operands.cpp.
__declspec(noinline) int Tuple::HasVolatilePASSrc(Tuple *instr)
{
    for (Tuple *p = instr->src; p; p = p->next)
        if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
            return 1;
    return 0;
}

// 0: nothing to do; 1: the tuple still has to be volatilized; 2: that is done.
static __forceinline int VolatilizeOneSided(Tuple *t)
{
    Tuple *l;
    for (l = t->dst; l; l = l->next)
        if (Tuple::HasVolatile(l)) {
            if (!Tuple::HasVolatilePASSrc(t)) {
                return 1;
            }
            if (!Tuple::HasVolatilePASSrc(t)) {
                Tuple::Volatilize(t, 0);
                return 2;
            }
            break;
        }
    for (l = t->src; l; l = l->next)
        if (Tuple::HasVolatile(l)) {
            if (!Tuple::HasVolatilePASDst(t)) {
                return 1;
            }
            break;
        }
    return 0;
}

// @ 0x100640c0 forced 0,1,2,3,4,5,9,10,11,12,15,16,18,19,22,23,25,26,29,30,17,20,24,27,28,13,14,6,7,8/21; frame align pad
void __fastcall MscVolatileCleanup(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int state = VolatilizeOneSided(t);
        if (state == 1)
            Tuple::Volatilize(t, 0);
        if (state)
            continue;
        Tuple *l;
        for (l = t->src; l; l = l->next)
            if (l->kind == KIND_PAS && (l->operandFlags & 0x100)) {
                if (!Tuple::HasVolatileDst(t))
                    Tuple::RemoveVolatilePASes(t, 1);
                break;
            }
        for (l = t->dst; l; l = l->next)
            if (l->kind == KIND_PAS && (l->operandFlags & 0x100)) {
                if (!Tuple::HasVolatile(t))
                    Tuple::RemoveVolatilePASes(t, 0);
                break;
            }
    }
}
