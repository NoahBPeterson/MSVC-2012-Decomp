#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(next)

// @ 0x10064330 forced 0,2,4,1,3; reg t264 eax
void LoadIndirs(Tuple *t)
{
    if (t->src->kind == 6) {
        Tuple *load = Tuple::MakeTmpUnary(0x13b, t->src->type, t->src, Tuple::InsertBefore, t);
        Tuple *old = t->src;
        Tuple::ReplaceAndUnlinkSrc(t, old, load->dst);
        Tuple::Free(old);
    }
    if (Read_kind(Read_next(t->src)) == 6) {
        Tuple *leaf = Read_next(t->src);
        Tuple *second = t->src->next;
        Tuple *load = Tuple::MakeTmpUnary(0x13b, leaf->type, second, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, t->src->next, load->dst);
    }
}
