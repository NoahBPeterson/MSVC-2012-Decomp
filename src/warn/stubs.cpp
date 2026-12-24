// Warning-pass functions still being worked on.
#include "fleet/warn_s075.h"

struct tagFUNC;
struct tagBLOCK;

// @ 0x101ec340 open other: finds multiple uses of a symbol, not byte-exact
int __fastcall WarnFindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    return 0;
}

// @ 0x101ec810 open other: injects a return of 0, not byte-exact
void __fastcall WrnInjectReturn0(tagFUNC *f, tagBLOCK *b, int n, tagBV *bv)
{
}

// @ 0x101ebf70 open other: recursive use search with nesting depth, not byte-exact
int __fastcall RecursivelyFindUseWithoutDef(tagFUNC *f, tagBLOCK *b, unsigned long x)
{
    return 0;
}
