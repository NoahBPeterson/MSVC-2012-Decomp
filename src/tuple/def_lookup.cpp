// build: ltcg /Ob1
#include "sym.h"
#include "context.h"

void PogoTupRemove(Tuple *);

// As in splice.cpp, Unlink leaves its argument in ecx for Free.
void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x100b9800 forced 0,2,1
void Tuple::RemoveEx(Tuple *t)
{
    if (tlsContext.profileMode)
        PogoTupRemove(t);
    Unlink(t);
    Free(t);
}

// Keep the destination search visible to LTCG: it preserves sym across calls.
Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (!((1u << dst->kind) & 6))
            continue;
        tagSYM *other = dst->sym;
        if (other->field_c != sym->field_c)
            continue;
        // For slices field_24 holds a byte length and field_28 the offset.
        if (other == sym || (other->field_28 < sym->field_28 + (long)sym->field_24 &&
                             sym->field_28 < other->field_28 + (long)other->field_24))
            return dst;
    }
    return 0;
}

// @ 0x1019f830 forced 0,1,2,3,4,5,9,6,8,10,7
Tuple *Tuple::FindDefSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->prev; t; t = t->prev) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *dst = FindDstSym(t, sym);
        if (dst) {
            if (out)
                *out = dst;
            return t;
        }
    }
    return 0;
}

// The linked callers specialize the instruction limit to INT_MAX.
// @ 0x10084710 forced 0,1,2,3,4,5,6,7,11,12,8,10,9
Tuple *Tuple::FindDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **out, int)
{
    int remaining = 0x7fffffff;
    for (t = t->prev; t; t = t->prev) {
        if (t->kind == KIND_BLOCK)
            break;
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *dst = FindDstSym(t, sym);
            if (dst) {
                if (out)
                    *out = dst;
                return t;
            }
        }
        if (!--remaining)
            break;
    }
    return 0;
}
