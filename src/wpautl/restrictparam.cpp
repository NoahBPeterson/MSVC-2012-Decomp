#include "symbol.h"
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[0xa];
    unsigned char flags_3f;
};

// 1 for a parameter that is declared __restrict.
// @ 0x1010dab0 forced 0,1,2,3,4,6,7,5,8; speed off
int WpaSymIsUserRestrict(tagSYM *sym)
{
    sym = sym->root;
    if (!sym->root->symbol || !(sym->flags_b & 0x20))
        return 0;
    tagSYMBOL *symbol = sym->symbol;
    return symbol && symbol->kind == 1 && (symbol->flags_3f & 1);
}
