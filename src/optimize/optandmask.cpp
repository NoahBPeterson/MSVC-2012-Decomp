// The bits that a shift by a constant leaves of its operand.
#include "tuple.h"
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct SizeWord { unsigned short size : 12; };
static __forceinline unsigned short SizeOf(const TupleType &type) { return ((SizeWord *)&type)->size; }
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
// @ 0x1016fe40 forced 0,2,3,4,5,6,1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
__int64 OptAndMask(Tuple *t)
{
    __int64 count = ((IntLeaf *)t->src->next)->value;
    if (t->opcode == 0x530)
        return (unsigned __int64)Tuple::FixIval(-1, TupleType((TyBaseType)2, SizeOf(t->type), (TyFEAlign)0)) >> (int)count;
    __int64 mask = Tuple::FixIval((__int64)-1 << (int)count, t->type);
    if (t->opcode == 0x537 && (t->type.bits & 0x1f000) == 0x1000)
        mask |= Tuple::FixIval((__int64)1 << (SizeOf(t->type) * 8 - 1), t->type);
    return mask;
}
