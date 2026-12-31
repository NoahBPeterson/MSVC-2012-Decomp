// Condition-code liveness check: does any later tuple conflict with the live condition codes?
#include "tuple.h"
#include "context.h"

struct tagSYM;


// @ 0x1008e130 exact
int __fastcall PpCcLiveAtTuple(Tuple *t)
{
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind == 0x1a)
            return 0;
        if (p->flags & 1) {
            tagSYM *sym = (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4);
            if (Tuple::FindSrcRegInterf(p, sym))
                return 1;
            if (Tuple::FindDstRegInterf(p, sym))
                return 0;
        }
    }
    return 0;
}
