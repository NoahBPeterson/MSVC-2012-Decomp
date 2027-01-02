// Late size optimisation: recognising "high bits are zero" tests on leaves.
#include "symbol.h"

// The colouring state of a symbol, as sizeopt.obj sees it.
extern int __fastcall SzoHiZeros(Tuple *);

// @ 0x101aa670 exact
int __fastcall SzoFindHighZero(tagSYM *sym, unsigned int high)
{
    tagSYM *p = sym->symbol_c;
    while (p) {
        if (p->size == 4) {
            if (p->depth >= high)
                return 1;
        }
        p = p->next;
    }
    return 0;
}

// @ 0x10142fc0 forced 0,2,5,7,3,4,6,1
int __fastcall SzoLeafHiZero(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind > 2) {
        if (kind != 7)
            return 0;
        return SzoHiZeros(t);
    }
    tagSYM *sym = (tagSYM *)t->sym;
    return sym->field_18 ? sym->depth : 0;
}

// @ 0x10141ec0 exact
int __fastcall SzoBaseLeafHiZeros(Tuple *t)
{
    unsigned char kind = t->kind;
    if ((unsigned char)(kind - 1) > 1)
        return 0;
    tagSYM *sym = (tagSYM *)t->sym;
    if (!sym->field_18)
        return -1;
    tagSYM *base = (tagSYM *)sym->symbol_c;
    tagSYM *p = (tagSYM *)base->field_18;
    tagSYM *q = p->link_34;
    if (q->size != (int)base)
        return 0;
    return base->depth;
}
