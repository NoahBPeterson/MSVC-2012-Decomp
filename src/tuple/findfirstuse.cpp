// build: ltcg
#include "tuple.h"
struct tagSYM {
    int field_0[3];
    tagSYM *base;                  // 0x0c
    int field_10[5];
    int size;                      // 0x24
    int offset;                    // 0x28
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline bool symsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->base == b->base && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The instruction after `t` that reads its destination; `use` gets the operand. A leaf between the instructions that
// stands for the same storage ends the search: `use` gets it, the result is 0.
// @ 0x1009a570 forced 0,19,1,2,3,4,5,6,9,10,21,22,26,12,11,18,7,8,13,14,23,24,20,25/15,16,17
Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; ; u = u->next) {
        // The explicit zero shares the return path with an overlapping leaf.
        if (!u) {
            u = 0;
            break;
        }
        if (u->instr) {
            Tuple *src = u->src;
            if (!src)
                continue;
            // Keep the separate empty-list test and end-of-scan retest.
            _ReadWriteBarrier();
            do {
                if (((1 << src->kind) & 6) && symsOverlap(src->sym, sym))
                    break;
                src = src->next;
            } while (src);
            _ReadWriteBarrier();
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (((1 << u->kind) & 0xffe) && ((1 << u->kind) & 6) && symsOverlap(u->sym, sym)) {
            if (use)
                *use = u;
            u = 0;
            break;
        }
    }
    return u;
}
