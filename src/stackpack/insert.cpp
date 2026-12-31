// Stack slot coloring: putting a symbol into one of a stack pack's two lists.
#include "symbol.h"


class StackPack {
    char field_0[0x1c];
    tagSYM *field_1c;
protected:
    void InsertStackElements(tagSYM *sym, tagSYM *into);
};

// @ 0x10091890 forced 0,4,5,6,7,1,2,3
void StackPack::InsertStackElements(tagSYM *sym, tagSYM *into)
{
    if (!sym) {
        if (field_1c)
            field_1c->next_38 = into;
        into->prev = field_1c;
        into->next_38 = 0;
        field_1c = into;
        return;
    }
    if (sym->prev)
        sym->prev->next_38 = into;
    into->prev = sym->prev;
    sym->prev = into;
    into->next_38 = sym;
}
