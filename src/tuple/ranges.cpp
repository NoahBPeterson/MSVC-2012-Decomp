#include "symbol.h"
#include "tuple.h"

tagSYM *SSGetBESym(tagSYMBOL *);

// @ 0x101b2d90 forced 0,4,5,1,2,3,7,6; speed off
Tuple *Tuple::FindNextLoweredInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & TUPLE_IS_INSTR) && (unsigned)t->opcode < 0x4f5 && (unsigned)t->opcode > 0)
            return t;
    return 0;
}

// @ 0x10118da0 forced 0,4,5,1,2,3,7,6; speed off
Tuple *Tuple::FindPrevLoweredInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if ((t->flags & TUPLE_IS_INSTR) && (unsigned)t->opcode < 0x4f5 && (unsigned)t->opcode > 0)
            return t;
    return 0;
}

// The linked two-opcode searches are specialized to their callers' constant pairs.
// @ 0x1016d940 forced 0,4,1,2,3,5,6; speed off
Tuple *Tuple::FindNextOpcode(Tuple *t, unsigned long, unsigned long)
{
    for (t = t->next; t; t = t->next)
        if (t->opcode == 0x82 || t->opcode == 0x212)
            return t;
    return 0;
}

// @ 0x101987f0 exact
Tuple *Tuple::FindNextOpcodeBB(Tuple *t, unsigned long, unsigned long)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == 0x7e || t->opcode == 0x141)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x1016da80 forced 0,3,1,5,7,2,4,6
tagSYM *Tuple::GetParameter(Tuple *t, int index)
{
    int number = 1;
    for (Tuple *param = t->parameters; param; param = param->next, ++number)
        if (number == index)
            return param->sym;
    return SSGetBESym(t->reg->symbol);
}

// @ 0x10194c60 forced 0,6,1,3,4,5,2,8,7,9
int Tuple::NumberTuplesInRange(Tuple *first, Tuple *last)
{
    unsigned number = 0;
    for (Tuple *t = first; t != last->next; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            t->rangeNumber = (unsigned short)++number;
        if (number >= 0xffff)
            return -1;
    }
    return number;
}
