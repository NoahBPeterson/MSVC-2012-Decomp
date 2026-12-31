#include "symbol.h"

// Links `sym` into the chain of equivalent symbols of `root`, behind `after`.
// @ 0x101b2c70 exact
void SymInsertEquivAt(tagSYM *root, tagSYM *after, tagSYM *sym)
{
    sym->base = root;
    sym->nextEquiv = after->nextEquiv;
    after->nextEquiv = sym;
}
