#include "symbol.h"

struct Leaves {
    char field_0[0xc];
    Tuple *first;
};
struct UseList {
    UseList *next;
    int field_4;
    Tuple *user;
};

// Turns a temporary with one use into a symbol with many.
// @ 0x1016c660 forced 0,4,8,9,10,1,2,6,7,3,5,11
void GoptChangeSDSUtoSDMU(tagSYM *sym)
{
    for (UseList *u = (UseList *)sym->uses_3c; u; u = u->next)
        if (u->user->block_ptr)
            for (Tuple *l = ((Leaves *)u->user->block_ptr)->first; l; l = l->next)
                if (l->kind == 1 && l->sym == sym) {
                    Tuple::ChangeToSym(l);
                    break;
                }
    Tuple::ChangeSDSUtoSDMU(sym->def);
}
