// Move generated EH code out of the way.
#include "tuple.h"

// @ 0x101f97e0 exact
void __fastcall WvmEhMoveCodeOut(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *first = (Tuple *)c->next;
    __assume(first != 0);                           // invented: gives `c` the original's register
    Tuple::MoveRangeBefore(first, a, b->prev);
}
