// Turns a shift left by a constant into a multiplication by the matching power of two.
#include "tuple.h"
#include "accessors.h"
// Turns a left shift by a constant into a multiplication.
struct tagSYM;
struct tagBLOCK;
unsigned long MapOpcode(unsigned long);
CHECKED_READ(value)
// The value of a constant that fits a long.
__forceinline long LongValue(Tuple *leaf)
{
    __int64 value = leaf->value;
    __assume(value == (long)value);
    return (long)value;
}
// A shift by a constant that gives 0 when the count is the width of the type or more.
static __forceinline __int64 ShiftLeft(__int64 value, Tuple *count, __int64 width)
{
    if (count->value < width)
        return value << LongValue(count);
    return 0;
}
// @ 0x101ac070 forced 0,1,2,3,4,5,7,9,8,6
int OptShlToMul(Tuple *t)
{
    Tuple *count = t->src->next;
    if (t->opcode != 0x530 || count->kind != 7)
        return 0;
    __int64 factor = ShiftLeft(1, count, t->type.size() * 8);
    count->value = Tuple::FixIval(factor, t->type);
    count->type = t->type;
    t->opcode = MapOpcode(0x52e);
    return 1;
}
