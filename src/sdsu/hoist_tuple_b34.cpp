// build: ltcg
// Gives an instruction's result a temporary of its own (sdsu.obj).
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;



struct tagSYM {
    char field_0[0xb];                              // 0x00
    unsigned char field_b;                          // 0x0b
};
struct tagSYMTAB {
    char field_0[0x18];                             // 0x00
    tagSYMTAB *field_18;                            // 0x18
};
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);

// The compiler's per-thread state starts at offset 8 of the thread's block.

// Defined here (the body of tuple/splice.cpp) so that the link knows it leaves its argument in ecx for the call of Free.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x1015d730 forced 0,1,2,4,5,6,8,7/3; frame align pad; reg _base$1 edx; reg _size$1 eax; reg t255 edx; reg t256 ecx; reg _use$1 ebx; prio _dst$1 last; reg t275 edi
void SduHoistTuple(Tuple *t)
{
    Tuple *dst = t->dst;
    TupleType type = t->type;
    Tuple *tmp = 0;
    unsigned base = type.BaseType();
    if (base == 6 || base == 7) {
        unsigned short size = type.size();
        __assume(size < 0x1000);                    // keeps the size a 16-bit value of its own
        CContext *state = &tlsContext;
        __assume(state != 0);
        tmp = Tuple::MakeUserVar(newnametab(((tagSYMTAB *)state->tls_dcd0)->field_18, 6, size, 1, MEMPOOL_ZERO, 4, 0, 0));
    } else {
        tmp = Tuple::MakeTmpVar(dst->type);
        tmp->sym->field_b |= 4;
    }
    Tuple *found;
    Tuple *use = Tuple::FindUse(t, &found);
    Tuple::ReplaceDst(t, dst, tmp);
    Tuple *leaf = Tuple::UseLeaf(tmp);
    Tuple *old = *(Tuple *volatile *)&found;        // volatile: the size below stays in ecx until it is an argument
    if (old) {
        leaf->sym = SymMakeEquiv(leaf->sym, old->type, old->type.size(), 0);
        leaf->type = old->type;
        if (use)
            Tuple::ReplaceSrc(use, old, leaf);
        else {
            Tuple::InsertBefore(old, leaf);
            Tuple::Unlink(old);
            Tuple::Free(old);
        }
    }
}
