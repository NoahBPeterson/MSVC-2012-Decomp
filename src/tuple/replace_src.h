#pragma once
#include "tuple.h"
// The members of a tuple that the operand replacement functions use.

// The mask in a local, returned by value, keeps the full-width `and` of the original (as in operand_links.cpp).
static __forceinline int leafKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
