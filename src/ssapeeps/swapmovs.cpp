#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"

// The assertion after the read keeps each of them a value of its own: the original reads these fields again.
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(t != 0);
    return reg;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int is_reg_operand(Tuple *t)
{
    if (t->kind != 1)
        return 0;
    tagSYM *reg = t->reg;
    return reg && reg->opcode == 1;
}

// The number of the register an operand names.
static __forceinline unsigned RegNumber(Tuple *t)
{
    unsigned number = RegOf(t)->number;
    __assume(t != 0);
    return number;
}

// The adjacent instruction must write outside registers 9 through 16.
// @ 0x10076110 forced 0,1,2,3,26,27,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,25,24; cse L7#2 off; cse L17#7 off; cse L17#10 off; cse L24#2 off; reg s495 ecx; reg s486 ecx
int __fastcall PpSsaSwapMovs(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!is_reg_operand(dst) || KindOf(t->src) != 7)
        return 0;
    if ((unsigned short)(t->type.bits & 0xfff) < 4)
        return 0;
    tagSYMBOL *reg = RegOf(dst)->sym;
    if (reg->number_20 < 9 || reg->number_20 > 0x10)
        return 0;
    Tuple *next = Tuple::FindNextInstrBB(t);
    if (!next)
        return 0;
    if (next->opcode_u32 != 0x13b) {
        if (next->opcode_u32 != 0x2b5)
            return 0;
        Tuple *s = next->src;
        if (!is_reg_operand(s) || !is_reg_operand(s->next) || RegNumber(s) != RegNumber(s->next))
            return 0;
    } else if (KindOf(next->src) != 7 || (unsigned short)(next->type.bits & 0xfff) < 4) {
        return 0;
    }
    if (!is_reg_operand(next->dst))
        return 0;
    tagSYMBOL *other = next->dst->reg->sym;
    if (other->number_20 >= 9 && other->number_20 <= 0x10)
        return 0;
    Tuple::MoveBefore(t, next);
    return 1;
}
