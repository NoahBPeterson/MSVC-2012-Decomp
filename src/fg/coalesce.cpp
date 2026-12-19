// build: ltcg
// Coalescing non-volatile memory references.
#include "fleet/tuple_s012.h"

// The two callees are defined here (as in tuple/splice.cpp) so the
// whole-program link knows Unlink keeps a in ecx and GetListTail keeps
// the dst value in edx across the call, as in the original build.
Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}

void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x101c1f00 exact
void __fastcall FgCoalesceNBRefs(Tuple *a, Tuple *b)
{
    Tuple::Unlink(a);
    a->next = b->dst;
    b->dst = a;
    Tuple *dst = a->dst;
    if (dst) {
        Tuple *tail = Tuple::GetListTail(a);
        tail->next = dst;
        a->dst = nullptr;
    }
}
