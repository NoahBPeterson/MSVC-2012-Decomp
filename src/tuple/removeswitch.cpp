#include "tuple.h"

// Removes a switch together with its list of cases.
// @ 0x10155870 exact
void Tuple::RemoveSwitch(Tuple *t)
{
    FreeList(t->cases);
    t->cases = 0;
    Remove(t, 0);
}
