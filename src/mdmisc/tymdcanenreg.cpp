// Says whether a value of the given floating-point type can live in a register.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
static __forceinline unsigned short SizeOf(TupleType type)
{
    return (unsigned short)type.bits & 0xfff;
}
static __forceinline bool IsPow2(unsigned x)
{
    return (x & (x - 1)) == 0;
}
// @ 0x100e0170 forced 0,1,7,8,2,3,4,5,6; prio s14 first
unsigned char TyMdCanEnReg(TupleType type)
{
    unsigned base = type.bits >> 12 & 0x1f;
    if ((base == 6 || base == 7) && SizeOf(type) && SizeOf(type) <= 8 && IsPow2(type.bits & 0xfff) && !tlsContext.managed)
        return 1;
    return 0;
}
