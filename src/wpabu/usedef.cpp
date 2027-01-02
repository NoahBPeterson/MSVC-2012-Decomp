class Tuple;
#include "symbol.h"

// Remembers the only definition of a symbol; a second one clears it for good.
// @ 0x10099810 forced 0,1,2,4,3
void WpaBUAddDef(tagSYM *sym, Tuple *def)
{
    if (!sym->manyDefs) {
        if (!sym->def_38) {
            sym->def_38 = def;
        } else {
            sym->def_38 = 0;
            sym->manyDefs = 1;
        }
    }
}

// Remembers the only use of a symbol; a second one clears it for good.
// @ 0x1009b680 forced 0,1,2,4,3
void WpaBUAddUse(tagSYM *sym, Tuple *use)
{
    if (!sym->manyUses) {
        if (!sym->use) {
            sym->use = use;
        } else {
            sym->use = 0;
            sym->manyUses = 1;
        }
    }
}
