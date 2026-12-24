// Type matching of actual and formal arguments.
#include "fleet/tuple_s012.h"

// The assertion keeps each comparison next to the read it belongs to, as the original has them.
static __forceinline int IsStructType(unsigned base) { __assume(base < 32); return base == 5; }

// @ 0x10094e80 forced 0,2,5,6,8,7,3,4,1
int __fastcall InlArgumentsTypeMatch(Tuple *actual, Tuple *formal)
{
    unsigned base1 = actual->type.BaseType();
    int actualIsStruct = IsStructType(base1);
    unsigned base2 = formal->type.BaseType();
    int formalIsStruct = IsStructType(base2);
    if (actualIsStruct != formalIsStruct)
        return 0;
    if (base1 == 5 && base2 == 5)
        return 1;
    if (((1 << base1) & 0x1e) && ((1 << base2) & 0x1e))
        return 1;
    if (((unsigned short)formal->type.bits & 0xfff) >= ((unsigned short)actual->type.bits & 0xfff))
        return 1;
    return 0;
}
