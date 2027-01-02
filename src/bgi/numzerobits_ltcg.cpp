// build: ltcg
// NumZeroBits and NextMaskFits (bgi.obj). The whole-program link knows that SSGetBESym leaves ecx (its argument) alone, so `a` is
// read from ecx after the call. SSGetBESym below is the
// real body (p2symtab-accessors/attributes.cpp, 0x1005fc70).
#include "fleet/bgi_s028.h"
#include "context.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &(*(BeSymMap *)tlsContext.symbolMap);
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// @ 0x101c8a60 exact
unsigned NumZeroBits(tagSYMBOL *a, tagSYMBOL *b)
{
    tagSYM *sym = SSGetBESym(a);
    unsigned c = (a->field_18 + 7 + sym->offset_24) & ~7u;
    return (b->field_18 - c) >> 3;
}

// Whole bytes that hold `value` units. Its callers all pass 8, so the link turns the division into a shift and stops
// passing the divisor.
__declspec(noinline) unsigned CeilDiv(unsigned value, unsigned divisor)
{
    unsigned quotient = value / divisor;
    if (value % divisor)
        ++quotient;
    return quotient;
}

// Whether `next` still fits into the 64-bit mask that starts `offset` bits before the end of `sym`. The __assume keeps the
// start a value of its own; without it the three terms are added in another order. The one on the sum does the same for
// the sum, which then stays in the register of `bits`. Both are invented.
// @ 0x101c8a20 exact
int NextMaskFits(tagFUNC *, tagSYMBOL *sym, tagSYMBOL *next, unsigned offset)
{
    unsigned bits = CeilDiv(SSGetBESym(next)->offset_24, 8);
    unsigned start = NumZeroBits(sym, next) + offset;
    __assume(start >= offset);
    bits += start;
    __assume(bits >= start);
    return bits <= 0x39;
}
