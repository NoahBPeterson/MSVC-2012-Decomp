#include "symbol.h"
struct tagSYMBOL;
int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
int WpaSymIsUserRestrict(tagSYM *sym);

// 1 when nothing else can point to what this symbol points to: declared by the user, or found out.
// @ 0x1010e1a0 forced 0,3,4,2,5,6,1
int WpaSymIsRestrict(tagSYM *sym, int user)
{
    if (user && WpaSymIsUserRestrict(sym))
        return 1;
    if (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->root->symbol))
        return 1;
    return 0;
}
