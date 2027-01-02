#include "accessors.h"
#include "tuple.h"

// c2.dll reads t->src->next again for every test: CHECKED_READ's accessors give those reads.
CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(kind)

// The constant of an integer tuple, read as the whole 64 bits.
static __forceinline unsigned __int64 TupleValue(const Tuple *t) { return t->value_u64; }

// The source operand of the tuple, and the constant operand that follows it.
static __forceinline Tuple *FirstSource(Tuple *t) { return Read_src(t); }
static __forceinline Tuple *SecondSource(Tuple *t) { return Read_next(Read_src(t)); }

// @ 0x101a63b0 forced 0,1,2,3,4,9,8,5,6,7; spill s27; reg t196 eax
int MsIntConsiderDiv(Tuple *t)
{
    unsigned base = (t->type.bits >> 12) & 31;
    unsigned mask = (1u << base) & 0x1e;
    if (mask) {
        unsigned char kind = Read_kind(SecondSource(t));
        if (kind == 7 && Read_kind(FirstSource(t)) != kind) {
            if ((TupleValue(SecondSource(t)) & 0xffffffff00000000ui64) == 0)
                return 1;
            if (base == 1 && (TupleValue(SecondSource(t)) & 0xffffffff80000000ui64) == 0xffffffff80000000ui64)
                return 1;
        }
    }
    return 0;
}

// @ 0x1004d9e0 forced 0,1,2,3,9,8,4,5,6,7; spill s293; recalc t238 on; reg t218 eax; reg s292 ebx; reg s296 esi; reg s297 edi; reg t227 edx; reg t234 ecx
int MsIntConsiderMul(Tuple *t)
{
    unsigned base = (t->type.bits >> 12) & 31;
    unsigned mask = (1u << base) & 0x1e;
    if (mask) {
        unsigned char kind = Read_kind(SecondSource(t));
        if (kind == 7) {
            if ((TupleValue(SecondSource(t)) & 0xffffffff00000000ui64) == 0)
                return 1;
            if (base == 1 && (TupleValue(SecondSource(t)) & 0xffffffff80000000ui64) == 0xffffffff80000000ui64)
                return 1;
            // Read twice, and signed: that keeps the two halves in registers of their own.
            if (!((__int64)TupleValue(SecondSource(t)) & ((__int64)TupleValue(SecondSource(t)) - 1)))
                return 1;
        }
    }
    return 0;
}
