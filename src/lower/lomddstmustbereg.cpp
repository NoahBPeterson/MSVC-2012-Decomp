// Lowering: whether an instruction's destination has to be a register.
#include "fleet/lower_main.h"
#include "operandrules.h"

// @ 0x101aab60 forced 0,1,13,15,2,7,8,5,6,9,10,11,12,14/3,4
unsigned char __fastcall LoMdDstMustBeReg(Tuple *t, Tuple *other, int arg)
{
    unsigned op = t->opcode;
    int cls = g_10006908[op].destination;
    switch (cls) {
    case 0:
        return 1;
    case 3:
        return 0;
    case 4:
        if (op > 0x2b2) {
            if (op != 0x32d && op != 0x32f)
                return arg != 0;
        } else if (op == 0x2b2 || op == 0x126 || op <= 0x122 || op == 0x54 || op == 0x56)
            return arg != 0;
        return t->src->kind != 1;
    default:
        __assume(0);
    }
}
