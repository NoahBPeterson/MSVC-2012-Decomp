// PpSsaSimpleHigh32BitsZero from ssapeeps.obj: whether the instruction that defines an operand clears the high half of
// its 64-bit register.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08: 1 is a register
    char field_9[3];
    int number;                                     // 0x0c
};

Tuple *PpSsaFindDef(Tuple *use, Tuple **def);

static __forceinline unsigned short TypeSize(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline bool IsRegister(Tuple *leaf)
{
    return leaf->kind == KIND_REG && leaf->reg && leaf->reg->kind == 1;
}

// @ 0x101a38f0 forced 0,1,2,3,4,5,6,7,8,9,23,24,25~,36,13,14,15,16,17,18,19~,22,29,44,30,10,11,12~,26,27,28,45,55,56,57,58,32,33,34,35~,20,21,46,47,48,49,50,51,52,59,60/31,37,38,39,41,42,43,53,54,40,61,62; speed off; counts entry=100000 L16#1=0/1 L20#1=9/1 L4#1=99/1 v@1=6:5,7:10000,10:500 v@2=2:10000,6:3000,22:3000,30:500,32:5,36:5,40:100,42:20,44:100,45:500,46:20,48:5,49:20,50:3000,52:5,54:5,56:100,58:5,61:20,62:1,63:20,64:3000,74:20,76:20,78:20,80:20,82:20,84:20,88:20,96:20,98:20 fill; cse L11#5 off; reg t416 edx; reg s9 ecx
// Returns the defining instruction when a 4-byte operation of a listed kind writes the register, 0 when the high half
// is not known to be zero. A phi (0x529) is left to the caller.
Tuple *PpSsaSimpleHigh32BitsZero(Tuple *t)
{
    Tuple *operand;
    Tuple *def = PpSsaFindDef(t, &operand);
    if (def->opcode == 0x529)
        return 0;
    switch ((unsigned)def->opcode) {
    case 0x53f:
    case 0x540:
        // The same register is written back: what counts is the definition of the second source.
        if (IsRegister(def->dst) && IsRegister(def->src->next) && def->dst->reg->number == def->src->next->reg->number)
            def = PpSsaFindDef(def->src->next, &operand);
        // fall through
    case 0xf:
    case 0x10:
    case 0x161:
        if (TypeSize(def) >= 4 && IsRegister(def->dst))
            return def;
        break;
    }
    if (TypeSize(def) != 4)
        return 0;
    switch ((unsigned)def->opcode) {
    case 0x2: case 0x3:
    case 0xa:
    case 0x13: case 0x14: case 0x15:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
    case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
    case 0x75: case 0x76:
    case 0xf3: case 0xf4: case 0xf5: case 0xf6: case 0xf7:
    case 0x114:
    case 0x13b:
    case 0x15b: case 0x15c: case 0x15d:
    case 0x160: case 0x161: case 0x162:
    case 0x169:
    case 0x16c: case 0x16d:
    case 0x215: case 0x216:
    case 0x21a: case 0x21b:
    case 0x288:
    case 0x28a:
    case 0x29e:
    case 0x2b5:
    case 0x4e1:
        return def;
    }
    return 0;
}
