// Lowering: deciding whether one register operand may stand in for another.
#include "tuple.h"
#include "operandrules.h"

// @ 0x1018f850 forced 0,1,2,3,4,5,7,6,8,9
int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b)
{
    unsigned op = b->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (op == 0x13b) {
        Tuple *operand = b->src;
        if (operand->kind != 6)
            operand = b->dst;
        if (operand->kind == 6 && operand->opcode == 0x504 && operand->src)
            return 0;
    }
    return g_10006908[op].kind != 2;
}
