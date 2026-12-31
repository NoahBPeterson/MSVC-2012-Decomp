// Whether a register operand of an instruction can become an immediate (mdmisc.obj).
#include "tuple.h"
#include "context.h"


struct tagMOD {
    unsigned char field_0[0x398];
    unsigned char field_398;        // 0x398
};

// The size in bytes, read as 16 bits as the original does.
#define SIZE_OF(t) (*(unsigned short *)&(t)->type.bits & 0xfff)

// @ 0x101a5250 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,21,35,36,17,18,19,22,23,24,25,26,28,13,14,15,16,27,20/29,30,31,32,33,34~
int MdmCanReplaceRegWithImmed(Tuple *t, Tuple *leaf, Tuple *immed)
{
    __int64 value = immed->ival;
    // `else return 0`: with the tests the other way round the compiler jumps on the opposite conditions first.
    if (value >= -0x80000000LL)
        ;
    else
        return 0;
    if (value <= 0x7fffffffLL)
        ;
    else
        return 0;
    if (leaf->operandFlags & 0x80)
        return 0;
    switch (t->opcode_u32) {
    case 3:
    case 0xa:
    case 0x16d:
    case 0x29e:
    case 0x2b5:
        if (leaf != t->src->next)
            return 0;
        // A 16-bit immediate changes the length of the instruction unless it fits in a byte.
        if (!(tlsContext.module->field_398 & 0x40) && SIZE_OF(immed) != 2 && SIZE_OF(leaf) == 2 &&
            (signed char)immed->ival != (int)immed->ival)
            return 0;
        return 1;
    case 0x21a:
    case 0x288:
    case 0x28a:
        // A shift count has to be less than the width.
        if (leaf != t->src->next)
            return 0;
        if (value > 0)
            ;
        else
            return 0;
        if (value < (int)(SIZE_OF(leaf) * 8))
            ;
        else
            return 0;
        return 1;
    case 0x13b:
        if (!(tlsContext.module->field_398 & 0x40) && SIZE_OF(immed) != 2 && SIZE_OF(leaf) == 2)
            return 0;
        return 1;
    }
    return 0;
}
