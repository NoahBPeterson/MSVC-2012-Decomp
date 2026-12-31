#include "func.h"

// Gives a function the floating-point flags of one that is inlined into it.
// @ 0x100b9dc0 forced 0,2,1
void FPMPropagateFlags(tagFUNC *to, tagFUNC *from)
{
    if (!(from->flags_e4 & 0x80))
        return;
    to->flags_20 |= from->flags_20 & 0x1000;
    to->flags_20 |= from->flags_20 & 0x10000;
    to->flags_20 |= from->flags_20 & 4;
    to->flags_20 |= from->flags_20 & 0x80;
    to->flags_e4 |= 0x80;
}
