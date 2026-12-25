#include "sym.h"

unsigned long MapOpcode(unsigned long);
tagSYM *SymKeyToSym(unsigned long);

// @ 0x1015a920 exact
void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == 3 ? 2 : 6);
}

// @ 0x1015a940 exact
void Tuple::ChangeToAddress(Tuple *t)
{
    SetKind(t, t->kind == 2 ? 3 : 5);
}

// @ 0x101899d0 forced 0,2,1
void Tuple::SetSymbolTag(Tuple *t, tagSYM *sym)
{
    long key = sym->field_20;
    if (key > 0xffff)
        key = 0xffff;
    t->symbolTag = (unsigned short)key;
}

// @ 0x1004d780 forced 0,2,1; speed off
tagSYM *Tuple::GetSymbolTag(Tuple *t)
{
    unsigned key = t->symbolTag;
    if (key && key != 0xffff)
        return SymKeyToSym(key);
    return 0;
}

// @ 0x10051a30 forced 0,1,3,6,7,2,4,5
tagSYM *Tuple::GetSymRef(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind <= 3)
        return t->sym;
    if (kind <= 4)
        return 0;
    if (kind <= 6)
        return t->indirectSym;
    return 0;
}

// @ 0x10181380 forced frame align pad
void Tuple::AppendSdsuDst(Tuple *instr, Tuple *leaf)
{
    AppendDst(instr, leaf);
    leaf->sym->sdsu.definition = instr;
}

// @ 0x101b3df0 forced 0,3,4,1,5,2,6,7
unsigned char Tuple::QueryDefsLeaf(Tuple *instr, Tuple *leaf)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (p == leaf)
            return 1;
    return 0;
}

// @ 0x100643b0 forced 0,3,1,2,4,6,7,5
int Tuple::HasVolatileSrc(Tuple *instr)
{
    for (Tuple *p = instr->src; p; p = p->next)
        if (HasVolatile(p))
            return 1;
    return 0;
}

// @ 0x10099530 forced 0,3,4,6,7,1,2,5
int Tuple::HasVolatileDst(Tuple *instr)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (HasVolatile(p))
            return 1;
    return 0;
}

// @ 0x1019d8d0 forced 0,1,3,4,5,8,2,6,7
int Tuple::HasVolatilePASSrc(Tuple *instr)
{
    for (Tuple *p = instr->src; p; p = p->next)
        if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
            return 1;
    return 0;
}

// @ 0x1019cc70 forced 0,4,1,3,2,6,5,7,8; speed off
int Tuple::HasVolatilePASDst(Tuple *instr)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
            return 1;
    return 0;
}
