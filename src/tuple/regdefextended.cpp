// Register definitions visible across straight-line block boundaries.
#include "tuple.h"
struct tagSYM;


// @ 0x1015d640 forced 0,13,14,1,10,11,15,17,12,16/2,3,4,5,6,7,8,9
Tuple *Tuple::FindRegDefExtendedBB(Tuple *instr, tagSYM *reg, Tuple **operand)
{
    *operand = 0;
    while ((instr = FindPrevInstr(instr)) != 0) {
        if (instr->kind == 0x11 && !instr->field_3c) {
            unsigned op = instr->opcode;
            if (op != 0x54d) {
                // Separate exits keep the two bounds as independent comparisons.
                if (op <= 0x5bb)
                    break;
                if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
                    return 0;
            }
        }
        if (instr->kind == 0xf)
            break;
        Tuple *dst = FindDstRegInterf(instr, reg);
        if (dst) {
            *operand = dst;
            return instr;
        }
    }
    return 0;
}
