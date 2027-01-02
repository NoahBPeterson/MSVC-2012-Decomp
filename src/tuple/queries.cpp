#include "sym.h"

// @ 0x100646e0 forced 0,3,1,4,2
Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}

// @ 0x10097a70 forced 0,3,1,4,2
Tuple *Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    t = t->prev;
    while (t && t->kind != kind)
        t = t->prev;
    return t;
}

// @ 0x101924f0 exact
Tuple *Tuple::FindNextOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x10190720 exact
Tuple *Tuple::FindPrevOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x101a2820 exact
int Tuple::IsCmov(Tuple *t)
{
    unsigned long opcode = t->opcode;
    return opcode >= 0x22 && opcode <= 0x31;
}

// @ 0x10156d90 exact
unsigned char Tuple::IsOpcodeAssertion(unsigned long opcode)
{
    return opcode >= 0x53f && opcode <= 0x544;
}

// @ 0x101a7e40 exact
unsigned char Tuple::QuerySideEffect(Tuple *t)
{
    return QuerySideEffectHelper(t, 1);
}

// @ 0x1019f820 exact
Tuple *Tuple::FindDef(Tuple *t, Tuple *leaf, Tuple **out)
{
    return FindDefSym(t, (tagSYM *)leaf->field_24, out);
}

// @ 0x101a7c00 exact
int Tuple::GetParameterNumber(Tuple *t, Tuple *param)
{
    return GetParameterNumberFromSym(t, (tagSYM *)param->field_24);
}

// @ 0x1009a540 forced 0,3,1,5,7,2,4,6; reg number esi
int Tuple::GetParameterNumberFromSym(Tuple *t, tagSYM *sym)
{
    sym = sym->root;
    int number = 1;
    for (Tuple *param = (Tuple *)t->field_2c; param; param = param->next, ++number)
        if (sym == ((tagSYM *)param->field_24)->root)
            return number;
    return -1;
}
