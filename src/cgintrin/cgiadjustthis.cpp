// Adjusts a this pointer by the displacement that a virtual base table entry gives.
#include "tuple.h"

extern TupleType g_103fa5bc;
extern TupleType g_103fa5c4;
extern TupleType g_103fa614;

unsigned long MapOpcode(unsigned long opcode);
static __forceinline long Low(const __int64 &value)
{
    return *(const long *)&value;
}
// The value of a tuple, as the integer constant it holds.
static __forceinline __int64 GetValue(const Tuple *t)
{
    return t->value;
}
// @ 0x10248e20 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on
Tuple *CgiAdjustThis(Tuple *t)
{
    Tuple *object = t->src;
    Tuple *dst = t->dst;
    Tuple *offset = object->next;
    Tuple *table = offset->next;
    offset->value = table->next->value + GetValue(offset);
    Tuple *entry = Tuple::MakeIndir(0x4fe, g_103fa5c4, 0, Low(GetValue(table)), object, 0, 0, 0xff);
    Tuple::MakeUnary(0x15c, g_103fa614, object, entry, Tuple::InsertBefore, t);
    Tuple *address = Tuple::MakeEa(0x4ff, g_103fa5bc, 0, Low(GetValue(offset)), dst, object);
    Tuple *result = Tuple::MakeUnary(0x114, g_103fa614, dst, address, Tuple::InsertBefore, t);
    t->opcode_u32 = MapOpcode(0x4f6);
    Tuple::Remove(t, 0);
    return result;
}
