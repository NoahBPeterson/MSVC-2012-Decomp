#include "tuple.h"

// 1 when an operand reads volatile memory, itself or through its address.
// @ 0x10064510 forced 0,1,4,5,2,3~
int Tuple::ReadsVolatile(Tuple *t)
{
    return HasVolatile(t) || (((1 << t->kind) & 0x60) && t->src && HasVolatile(t->src));
}
