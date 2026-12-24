// Whether an instruction tuple is a copy (a move of a value into another place).
#include "tuple.h"

// @ 0x10069170 forced 0,1,2,3,14,4,5,6,7,8,15,16,13,9,10,11,12
int __fastcall NColMdIsCopyInstr(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d:
    case 0x142: case 0x143:
    case 0x326: case 0x327:
    case 0x32a: case 0x32b:
        return 1;
    case 0x154: case 0x159:
    case 0x33e: case 0x342:
        return ((unsigned)t->type.bits & 0x1f000) == 0x5000;
    default:
        return 0;
    }
}
