#include "symlist.h"
struct tagSYMBOL;
class SymbolEmission {
    static int CompareSymListOrder(tagSYMLIST *a, tagSYMLIST *b);
    static int CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b);
};

// Sort order of two symbol list entries: that of their symbols.
// @ 0x1011c710 exact
int SymbolEmission::CompareSymListOrder(tagSYMLIST *a, tagSYMLIST *b)
{
    return CompareSymOrderInternal(a->symbol, b->symbol);
}
