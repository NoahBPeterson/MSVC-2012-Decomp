// Merges two operands that share a factor into one product of the factor and the combined rest.
#include "tuple.h"
struct tagSYM;
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

Tuple *FactGetCommonFactor(Tuple *a, Tuple *b, unsigned long opcode);
Tuple *FactGetRem(Tuple *operand, Tuple *factor, unsigned long opcode, unsigned long wrapper);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
// @ 0x1004d1a0 forced 0,2,3,4,6,7,8,10,11,12,9,1,5; frame align pad
void FactMergeFact(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode, unsigned long wrapper)
{
    Tuple *factor = FactGetCommonFactor(a, b, opcode);
    Tuple::UnlinkSrc(expr, a);
    Tuple::UnlinkSrc(expr, b);
    Tuple *remA = FactGetRem(a, factor, opcode, wrapper);
    Tuple *remB = FactGetRem(b, factor, opcode, wrapper);
    Tuple *rest;
    if (expr->opcode_u32 == 0x53d)
        rest = Tuple::MakeTmpCompare(0x53d, expr->type, remA, remB, 0, 0);
    else
        rest = Tuple::MakeTmpBinary(expr->opcode_u32, expr->type, remA, remB, 0, 0);
    if (!In(rest->kind, 0xffe)) {
        Tuple::DetachInstrMemRefRegs(rest);
        rest->mode = 2;
    }
    rest = OptConstFold(rest, 0);
    Tuple *product;
    if (opcode == 0x537 || opcode == 0x530)
        product = Tuple::MakeTmpBinary(opcode, expr->type, rest, factor, 0, 0);
    else
        product = Tuple::MakeTmpBinary(opcode, expr->type, factor, rest, 0, 0);
    if (!In(product->kind, 0xffe)) {
        Tuple::DetachInstrMemRefRegs(product);
        product->mode = 2;
    }
    Tuple::CopyDebugTags(product, expr);
    product->next = expr->src;
    expr->src = product;
}
