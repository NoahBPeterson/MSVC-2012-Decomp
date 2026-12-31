// build: ltcg /Ob1
// Whether the value of an integer expression is known not to be negative.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct SizeWord { unsigned short size : 12; };
static __forceinline unsigned short SizeOf(const TupleType &type) { return ((SizeWord *)&type)->size; }
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
// The link gives the callee its constant argument, so its body has to be here.
__declspec(noinline) __int64 OptAdjustLongVal(Tuple *t, long)
{
    const long minimum = -2147483647L - 1;
    unsigned short size = SizeOf(t->type);
    if (size == sizeof(long))
        return minimum;
    unsigned __int64 value;
    if (size > sizeof(long)) {
        value = minimum;
        for (unsigned i = SizeOf(t->type) - sizeof(long); i; --i)
            value <<= 8;
    } else
        value = minimum >> (8 * (sizeof(long) - SizeOf(t->type)));
    return value;
}
// @ 0x1016f2d0 forced 0,1,21,22,4,5,6,7,9,12,13,14,15,16,18,19,20,2,3,17/8,10,11
int OptIsPositive(Tuple *t)
{
    if (!(t->flags & 1)) {
        if (t->opcode == 0x4f7 && !(OptAdjustLongVal(t, -2147483647L - 1) & ((IntLeaf *)t)->value))
            return 1;
    } else {
        Tuple *left = t->src;
        Tuple *right = left->next;
        switch (t->opcode) {
        case 0x514: {
            unsigned base = left->type.bits >> 12 & 0x1f;
            if (!(1 << base & 0x1e) || SizeOf(left->type) > SizeOf(t->type))
                break;
            return (base == 2 && SizeOf(left->type) < SizeOf(t->type)) || OptIsPositive(left);
        }
        case 0x531:
            if (OptIsPositive(left) || OptIsPositive(right))
                return 1;
            break;
        case 0x537:
            if (((t->type.bits & 0x1f000) == 0x2000 && right->kind == 7) || OptIsPositive(left))
                return 1;
            break;
        }
    }
    return 0;
}
