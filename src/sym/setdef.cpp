#include "symbol.h"
class Tuple;

// Records the definition for a symbol and everything that overlaps it.
// @ 0x101137a0 forced 0,6,1,4,5,7,2,3~
void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}
