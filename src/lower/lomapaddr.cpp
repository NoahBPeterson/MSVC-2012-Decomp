// Makes the address of a memory operand as a value.
#include "tuple.h"
#include "symbol.h"
enum tagMEMPOOL { MEMPOOL_0 };
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa7b8;

// The scale of a memory operand, as the original reads it: the low four bits, which the __assume tells.
static __forceinline unsigned ScaleOf(Tuple *t) { unsigned value = t->operandFlags & 0xf; __assume(value <= 0xf); return value; }
// @ 0x100463c0 forced 0,1,2,3,4,5,16,17,13,15,6,8,9,10,12,11/7,14; frame align pad
Tuple *LoMapAddr(Tuple *t)
{
    Tuple *address;
    switch (t->kind) {
    case 1:
        address = Tuple::MakeDataAddr(t->sym->kind == 7 ? 0x4fd : 0x4fc, t->sym);
        break;
    case 2:
        address = Tuple::MakeDataAddr(t->opcode, t->sym);
        break;
    default:
        if (t->opcode == 0x4fe && !t->field_38 && !t->indirect)
            address = Tuple::Copy(t->src, MEMPOOL_0);
        else if (t->opcode == 0x504)
            address = Tuple::MakeIntConst(g_103fa7b8, t->field_38);
        else {
            Tuple *base = t->src;
            if (base)
                base = Tuple::Copy(base, MEMPOOL_0);
            Tuple *index = t->dst;
            if (index)
                index = Tuple::Copy(index, MEMPOOL_0);
            address = Tuple::MakeEa(t->opcode, g_103fa7b8, t->indirect, t->field_38, base, index);
            address->scale = ScaleOf(t);
        }
    }
    return address;
}
