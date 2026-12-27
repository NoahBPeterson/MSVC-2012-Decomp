#include "sym.h"
#include "context.h"

// @ 0x100482e0 forced 0,4,1,6,2,3,5
Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x10103200 forced 0,4,1,6,2,5,3
Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x101a4440 forced 0,4,1,2,6,3,5
Tuple *Tuple::FindPrevInstrEBB(Tuple *t)
{
    for (t = t->prev; t && t->kind != KIND_LABEL; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x1016b660 forced 0,5,1,2,7,3,4,6
Tuple *Tuple::FindNextLabelOrInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x100b57a0 forced 0,5,1,7,2,3,4,6
Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
        if (t->kind == KIND_LABEL)
            return t;
    }
    return 0;
}

// @ 0x1015cd80 forced 0,4,1,6,2,3,5
Tuple *Tuple::FindNextOp(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->kind == 0xc)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// No preceding label or branch: keep the original position.
// @ 0x10188be0 forced 0,1,5,2,3,4,6,7
Tuple *Tuple::PrevLabelOrBranch(Tuple *t)
{
    if (t) {
        for (Tuple *p = t->prev; p; p = p->prev)
            if (p->kind == KIND_LABEL || p->kind == 0x11)
                return p;
    }
    return t;
}

// @ 0x100b33d0 exact
int Tuple::HasBranchLabel(Tuple *t)
{
    Tuple *src = t->src;
    int found = 0;
    unsigned char kind = src->kind;
    __assume(src != 0);             // says nothing new, but keeps the read apart: that gives the original's registers
    if (kind == 4 && src->sym->kind == 3 && src->sym->label.target)
        found = 1;
    return found;
}

// @ 0x1008f8d0 forced 0,4,1,2,5,3
Tuple *Tuple::FindReg(Tuple *list, tagSYM *reg)
{
    while (list) {
        if (list->kind == KIND_REG && list->reg == reg)
            break;
        list = list->next;
    }
    return list;
}

// @ 0x10185ee0 exact
int Tuple::ListUsesReg(Tuple *list, tagSYM *reg)
{
    ++((unsigned &)tlsContext.labelGeneration);
    return ListUsesRegInternal(list, reg);
}
