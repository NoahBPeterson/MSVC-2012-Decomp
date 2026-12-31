// Finds the segment name that a code segment intrinsic was given, when it is usable.
#include "tuple.h"
struct tagSYMBOL;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x10];
    Tuple *def;
};
char *PogoOptExtractSegName(tagSYMBOL *symbol, int copy);
// Says whether a leaf's kind is one of the given kinds.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x10214030 exact
tagSYMBOL *PogoOptCodesegIntrinsicSegName(Tuple *t)
{
    Tuple *leaf = t->src;
    if (leaf && In(leaf->kind, 0x1e)) {
        Tuple *def = leaf->sym->def;
        if (def && def->src && In(def->src->kind, 0x1e)) {
            tagSYMBOL *symbol = def->src->sym->symbol;
            if (symbol && PogoOptExtractSegName(symbol, 0))
                return symbol;
        }
    }
    return 0;
}
