// Convert a scalar or vector operation to its packed store-chain opcode.
#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
union tagYMMVALTYPE;

int MscIsTupCopy(Tuple *, int);
int MscIsMisAligned(Tuple *, int);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);

// @ 0x10171740 open 91% layout: cold dispatch and copy fallback use different registers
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

    case 0xd: case 0xe: case 0x2b6: case 0x2b7:
    case 0x2e4: case 0x2e5: case 0x3e8: case 0x3e9:
        result = t->opcode;
        break;
    default:
        if (MscIsTupCopy(t, 0)) {
            if ((1u << t->type.BaseType()) & 0x1e)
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
