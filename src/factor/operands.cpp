#include "tuple.h"
#include "context.h"

Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptInsertUnary(unsigned long, Tuple *, Tuple *);
Tuple *OptPeeps(Tuple *, Tuple *);
int FactCmpConst(Tuple *, Tuple *);
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);

// @ 0x100af010 forced 0,2,9,3,4,5,7,8,1,6; cse L10#5 off; reg t180 esi; order 0 5 < 4
Tuple *FactGetFactor(Tuple *expr)
{
    unsigned long op = expr->opcode;
    if (op == tlsContext.tls_dc44)
        expr = expr->src;
    if (expr->opcode == tlsContext.tls_dc40) {
        if (tlsContext.tls_dc40 == 0x537 || tlsContext.tls_dc40 == 0x530)
            expr = expr->src->next;
        else
            expr = expr->src;
        if (expr->opcode == tlsContext.tls_dc44)
            expr = expr->src;
    }
    return expr;
}

// @ 0x1016ecc0 forced 0,1,2,4,5,7,8,9,10,6,3; conv ??$MscMergeSort@VTuple@@@@YIPAVTuple@@PAV0@P6IH00@ZPAPAV0@@Z dead=2; frame align pad
void FactConstSort(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *operand = src->opcode == wrapper ? src->src : src;
        if (operand->opcode == opcode)
            FactConstSort(operand, 0x4f6, wrapper);
    }
    if (Tuple::IsOpcodeCommutative(expr->opcode))
        expr->src = MscMergeSort(expr->src, FactCmpConst, (Tuple **)0);
}

// As in OptInsertUnary the linked unary opcode is always 0x516.
// @ 0x10170f70 forced 0,3,4,1,5,9,2,6,7,8; frame align pad; conv ?OptInsertUnary@@YIPAVTuple@@KPAV1@0@Z dead=0
Tuple *FactUnary(Tuple *expr, Tuple *parent, unsigned long)
{
    for (Tuple *src = expr->src; src; src = src->next)
        if (src->opcode != 0x516)
            return expr;
    Tuple *next;
    for (Tuple *src = expr->src; src; src = next) {
        next = src->next;
        OptLiftSrc(src, expr);
    }
    Tuple *unary = OptInsertUnary(0x516, expr, parent);
    tlsContext.changed = 1;
    return OptPeeps(unary, parent);
}
