#include "symtab.h"
#include "context.h"

// @ 0x10101b20 exact
void SSSetBESym(tagSYMBOL *sym, tagSYM *beSym)
{
    (*(FESYMMAP *)tlsContext.symbolMap).SetBeSym(sym, beSym);
}

// @ 0x10084f00 exact
int SSGetIsExpanding(tagSYMBOL *sym)
{
    return (*(FESYMMAP *)tlsContext.symbolMap).GetIsExpanding(sym);
}

// @ 0x10197eb0 exact
int SSGetIsBottomUpSafe(tagSYMBOL *sym)
{
    return (*(FESYMMAP *)tlsContext.symbolMap).GetIsBottomUpSafe(sym);
}

// @ 0x100f5480 forced conv ?SetIsBottomUpSafe@FESYMMAP@@QAEXPAUtagSYMBOL@@H@Z dead=2
void SSMarkIsBottomUpSafe(tagSYMBOL *sym)
{
    (*(FESYMMAP *)tlsContext.symbolMap).SetIsBottomUpSafe(sym, 1);
}

// @ 0x1019b210 exact
int SSSetIsVisited(tagSYMBOL *sym, int value)
{
    (*(FESYMMAP *)tlsContext.symbolMap).SetIsVisited(sym, value);
    return value;
}

// @ 0x1005e880 exact
unsigned SSSetPASIndex(tagSYMBOL *sym, unsigned index)
{
    return (*(FESYMMAP *)tlsContext.symbolMap).GetEntry(sym, true, false)->pasIndex = index;
}
