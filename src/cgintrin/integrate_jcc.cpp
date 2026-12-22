#include "tuple.h"
struct tagSYM { char field_0[8]; unsigned char kind; };
unsigned char CCPTupCondcode(Tuple *);
int CgiAllUsesCompareWithZero(Tuple *, int, int *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1014f030 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,15,16,18,14,17
int CgiCanIntegrateJcc(Tuple *instr, Tuple **compare, Tuple **branch, unsigned char *condition)
{
    Tuple *cmp = instr->next;
    Tuple *dst = instr->dst;
    if (!cmp || !(cmp->flags & 1) || cmp->opcode != 0x32)
        return 0;
    Tuple *lhs = cmp->src;
    unsigned char kind = lhs->next->kind;
    _ReadWriteBarrier(); // The zero check fetches the second operand again.
    if (kind != 7 || lhs->next->field_28 || lhs->next->field_2c)
        return 0;
    Tuple *result = cmp->dst;
    unsigned mask = (1u << result->kind) & 6;
    __assume(mask <= 6);
    if (!mask || result->sym->kind != 3 || !Tuple::FindSrcSym(cmp, dst->sym))
        return 0;
    Tuple *jcc = cmp->next;
    if (!jcc || !(jcc->flags & 1) || jcc->opcode != 0xff || !Tuple::FindSrcSym(jcc, result->sym))
        return 0;
    unsigned char cc = CCPTupCondcode(jcc);
    if ((cc != 2 && cc != 1) || !CgiAllUsesCompareWithZero(instr, 1, 0))
        return 0;
    *compare = cmp;
    *branch = jcc;
    *condition = cc;
    return 1;
}
