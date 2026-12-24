// Classify an instruction for the decoder by opcode, operands and memory use.
// The cases are the opcodes whose entry in the K8 table (0x10012788) has bit 0x40 at +4:
// SchmdDagDecoder calls this for no other.
#include "tuple.h"
#include "sym.h"
#include "accessors.h"

enum { KIND_INT_CONST = 7 };

extern const unsigned long RegAttrib[];
int __fastcall SchmdHasMemoryAccesses(Tuple *t, int which, int scanSrc);

// Two reads through these accessors stay two loads, as in the original.
CHECKED_READ(next)
CHECKED_READ(kind)

static __forceinline unsigned BaseType(Tuple *op)
{
    return (op->type.bits >> 12) & 0x1f;
}

// @ 0x100e6520 forced 0,1,2,8,9,10,11,12,22,23,24,28,6,7,5,3,4,19,20,21,13,14/29,31,32,30,15,16,17,18,25,26,27; speed off; counts entry=100000 fill v@1=2:82000,4:18000,6:5,8:2,10:200,12:5,14:5,16:5,18:5 v@2=1:0,2:0,4:82000 v@3=1:0,2:0,4:5 L17#1=17990/10 L19#1=5/17985 L19#2=17980/5 L19#3=0/5; spill k2; reg t254 ecx
int __fastcall SchmdDecoderCallbacks(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0xf5:
        switch ((unsigned short)t->type.bits & 0xfff) {
        case 1: return 1;
        case 2: return 3;
        }
        return 1;
    case 0x163:
        switch ((unsigned short)t->type.bits & 0xfff) {
        case 1: return 1;
        case 2: return 3;
        }
        return 2;
    case 0x13e:
    case 0x328:
        if (SchmdHasMemoryAccesses(t, 1, 0))
            return 1;
        if (t->src->kind == KIND_REG && (BaseType(t->src) == 1 || BaseType(t->src) == 2))
            return 3;
        return 2;
    case 0x158:
        if (t->dst->kind == KIND_REG && (RegAttrib[t->dst->reg->field_20] & 2))
            return 3;
        return SchmdHasMemoryAccesses(t, 1, 0) ? 2 : 1;
    case 0x200:
    case 0x203: {
        unsigned char kind = Read_kind(Read_next(t->src)); // tested again in the read of the value, as an accessor would
        if (kind == KIND_INT_CONST && (kind == KIND_INT_CONST ? (char)Read_next(t->src)->field_28 : 0) == 1)
            return 1;
        return 3;
    }
    case 0x151:
    case 0x33c: // 0x33d comes here too; naming it makes a range of the two and another compare chain
        return SchmdHasMemoryAccesses(t, 1, 0) ? 1 : 2;
    default:
        __assume(0);
    }
}
