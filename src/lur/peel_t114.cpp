// Peeling one iteration of a loop, lur.obj.
#include "lur.h"

Tuple *LurDeriveBottomOfCopy(Tuple *copy);

// @ 0x10172c20 forced 0,1,3/2; shrinkwrap off; reg t142 ecx
Tuple *__fastcall LurPeelBody(tagLOOP *loop, Tuple *t, Tuple **out, Tuple *a, int b)
{
    (void)a; (void)b;
    Tuple *first = loop->header->first->next;
    if (first != t) {
        Tuple::Unlink(first);
        Tuple *saved = t->next;
        t->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->first, 0);
        t->next = saved;
        Tuple::InsertAfter(loop->header->first, first);
        *out = LurDeriveBottomOfCopy(copy);
        return copy;
    }
    first->next = 0;
    *out = first;
    return first;
}
