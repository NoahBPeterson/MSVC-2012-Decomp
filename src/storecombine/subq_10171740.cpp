// build: ltcg
// Convert a scalar or vector operation to its packed store-chain opcode.
#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
union tagYMMVALTYPE;

// Two callees with bodies: PpSsaGetPackedOpcode relies on the first ignoring its second argument and on the second
// leaving ecx alone (the same operand is passed on to MscIsFloatOrVectorConstant).
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
        return 1;
    case 0x151: case 0x33c:
        return ((unsigned short)t->type.bits & 0xfff) < 16;
    }
    return 0;
}

struct SymAlign {
    char field_0[0x30];
    unsigned char align;
};

__declspec(noinline) int MscIsMisAligned(Tuple *t, int align)
{
    if (!t)
        return 0;
    if (align < 0x10)
        return 0;
    unsigned int curAlign = 1;
    if (t->kind == 6) {
        unsigned int a = *((unsigned char *)t + 0x3c);
        if (a >= curAlign)
            curAlign = a;
    } else if (t->kind == 2) {
        curAlign = ((SymAlign *)t->sym)->align;
    } else {
        return 0;
    }
    unsigned int req = 0;
    unsigned int tmp = (unsigned int)align;
    while (tmp >>= 1)
        req++;
    req++;
    return curAlign < (unsigned int)(unsigned char)req;
}
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);

// @ 0x10171740 open 91% other: the lines of docs/forced/10171740.txt make it byte-exact (586 bytes, cold piece and tables too), but the check cannot see it: tools/lib/linked.py sizes the byte table of a cold jump table by the last `cmp reg, N` it met in the cold piece, and here that range check (cmp eax, 0x11) stands in the hot piece, so it takes 1 byte of the table for 18 and says "a cold piece of 161 bytes, the original's has 178"
unsigned long PpSsaGetPackedOpcode(Tuple *t, int width)
{
    unsigned long result = 0x4f6;
    switch ((unsigned long)t->opcode) {
    case 6: result = 4; break;
    case 7: result = 5; break;
    case 0x79: result = 0x77; break;
    case 0x7a: result = 0x78; break;
    case 0x166: result = 0x164; break;
    case 0x167: result = 0x165; break;
    case 0x294: case 0x296: result = 0x294; break;
    case 0x295: case 0x297: result = 0x295; break;
    case 0x2a1: result = 0x29f; break;
    case 0x2a2: result = 0x2a0; break;
    case 0x2d6: case 0x2d8: result = 0x2d6; break;
    case 0x2d7: case 0x2d9: result = 0x2d7; break;
    case 0x309: case 0x30b: result = 0x309; break;
    case 0x30a: case 0x30c: result = 0x30a; break;
    case 0x347: case 0x349: result = 0x347; break;
    case 0x348: case 0x34a: result = 0x348; break;
    case 0x3d7: case 0x3d9: result = 0x3d7; break;
    case 0x3d8: case 0x3da: result = 0x3d8; break;
    case 0x3dc: case 0x3de: result = 0x3dc; break;
    case 0x3dd: case 0x3df: result = 0x3dd; break;

    // An opcode that is packed already. One statement per group: only then is a group's test one range check. The
    // original reads the opcode again here, which volatile gives.
    case 0xd: case 0xe: result = *(volatile unsigned long *)&t->opcode; break;
    case 0x2b6: case 0x2b7: result = *(volatile unsigned long *)&t->opcode; break;
    case 0x2e4: case 0x2e5: result = *(volatile unsigned long *)&t->opcode; break;
    case 0x3e8: case 0x3e9: result = *(volatile unsigned long *)&t->opcode; break;
    default:
        if (MscIsTupCopy(t, 0)) {
            if ((1u << (t->type.bits >> 12 & 0x1f)) & 0x1e)
                result = 0x13b;
            else {
                // Check the memory side of the copy.
                Tuple *operand = t->src;
                if (operand->kind == KIND_REG && operand->reg && operand->reg->kind == 1)
                    operand = t->dst;
                if (MscIsMisAligned(operand, width) && !MscIsFloatOrVectorConstant(operand, 0))
                    result = 0x15f;
                else
                    result = 0x13d;
            }
        }
        break;
    }
    return result;
}
