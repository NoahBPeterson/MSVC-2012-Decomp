// Whether a tuple's symbol has an increment that is not a basic induction update.
#include "tuple.h"
#include "symbol.h"

struct IncNode {
    IncNode *next;                                 // 0
    tagSYM *sym;                                   // 4
};

// @ 0x101a2900 forced 0,3,4,1,2,6,7,5
unsigned char __fastcall LoptHasNonBasicIncrement(Tuple *t)
{
    for (IncNode *p = (IncNode *)t->sym->uses_5c; p; p = p->next)
        if (p->sym->field_25 != 4)
            return 1;
    return 0;
}
