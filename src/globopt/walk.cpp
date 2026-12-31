// Walking the global optimiser's lists.
#include "symbol.h"
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};
struct AliasRef {
    char pad_0[0x25];
    unsigned char kind;
};

// @ 0x1019fbc0 forced 0,2,3,1
Tuple *GoptWalkList(tagGOPTLIST **list)
{
    tagGOPTLIST ** __restrict p = list;
    tagGOPTLIST *l = *p;
    if (!l)
        return 0;
    *p = l->next;
    return (Tuple *)l->item;
}

// @ 0x10197e90 exact
void GoptSingleUseCpropAliasRefSym(tagSYM *sym)
{
    for (tagGOPTLIST *l = sym->aliasRefs; l; l = l->next)
        ((AliasRef *)l->item)->kind = 0xb;
}
