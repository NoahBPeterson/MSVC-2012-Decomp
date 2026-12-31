#include "symbol.h"
#include "tuple.h"
void SymSetSyDef(tagSYM *sym, Tuple *def);

// Turns the result of an instruction and its only use into a symbol that can have more uses.
// @ 0x1016c6a0 exact
void Tuple::ChangeSDSUtoSDMU(Tuple *t)
{
    Tuple *use;
    Tuple *dst = t->dst;
    FindUse(t, &use);
    if (dst->kind != 2)
        ChangeToSym(dst);
    if (use->kind != 2)
        ChangeToSym(use);
    tagSYM *sym = dst->sym;
    if (!sym->base->overlaps_10)
        sym->def = 0;
    else
        SymSetSyDef(sym, 0);
}
