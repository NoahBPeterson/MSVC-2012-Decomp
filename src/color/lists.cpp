// Walking and editing the old allocator's lists.
#include "color.h"

// @ 0x101bcf40 exact
tagSYM *__fastcall UnlinkFromList(tagSYM *list, tagSYM *sym)
{
    tagSYM *p = list->nextList;
    if (list == sym)
        return p;
    tagSYM *prev = list;
    while (p != sym) {
        prev = p;
        p = p->nextList;
    }
    prev->nextList = sym->nextList;
    return list;
}

// Is the symbol's defining register used again later in the tuple stream?
// @ 0x101bd0f0 exact
int __fastcall UsedAgain(Tuple *t)
{
    tagSYM *sym = t->sym28;
    for (t = t->next; t; t = t->next)
        if (t->kind == 1 && t->sym28 == sym)
            return 1;
    return 0;
}

// @ 0x101baa60 exact
int __fastcall LiveAtLoopEdges(tagLOOP *loop, unsigned bits)
{
    if (!(loop->header->flags_24 & (int)bits))
        return 0;
    for (tagBLOCKLIST *e = loop->edges; e; e = e->next)
        if (!((int)e->block->field_28 & (int)bits))
            return 0;
    return 1;
}

// @ 0x101bd160 exact
int __fastcall UsesNonGlobregRegs(Tuple *t)
{
    for (t = t->src; t; t = t->next)
        if (t->kind == 1 && t->sym28->kind != 2)
            return 1;
    return 0;
}

// @ 0x101b7610 exact
int __fastcall ColOprIsPhysreg(Tuple *opr, tagSYM *sym)
{
    if (opr->kind != 1)
        return 0;
    tagSYM *s = opr->sym28;
    if (s->kind == 2)
        return s->phys == sym;
    if (s->kind == 1)
        return s == sym;
    return 0;
}
