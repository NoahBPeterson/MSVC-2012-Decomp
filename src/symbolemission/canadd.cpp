#include "fesymbol.h"
class SymbolEmission {
public:
    static int CanAddToEmitList(tagSYMBOL *sym);
};

// 0 for the kinds of symbol that are never put on the emission list.
// @ 0x10199e90 exact
int SymbolEmission::CanAddToEmitList(tagSYMBOL *sym)
{
    if (sym->kind == 1 && (sym->linkage == 1 || sym->linkage == 3))
        return 0;
    if (sym->kind == 7 || sym->kind == 11 || sym->kind == 8)
        return 0;
    return 1;
}
