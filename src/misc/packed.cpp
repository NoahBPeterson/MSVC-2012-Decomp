// Packed-bitwise predicate in misc.obj.
#include "tuple.h"

// @ 0x101d5ff0 exact
int __fastcall MscIsPackedBitwiseOperationForScalar(Tuple *t)
{
    if ((unsigned short)(t->type.bits & 0xfff) >= 0x10)
        return 0;
    switch ((unsigned)t->opcode) {
    case 0xb: case 0xc: case 0xd: case 0xe:
    case 0x16e: case 0x16f:
    case 0x2b6: case 0x2b7:
    case 0x2e2: case 0x2e3: case 0x2e4: case 0x2e5:
    case 0x34b: case 0x34c:
    case 0x3e8: case 0x3e9:
        return 1;
    }
    return 0;
}
