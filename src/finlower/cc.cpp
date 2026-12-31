// Condition-code liveness tests (finlower.obj).
#include "symbol.h"
#include "tuple.h"
#include "context.h"


// @ 0x10196db0 exact
int __fastcall LoCheckCCLiveness(Tuple *t)
{
    while (t) {
        if (t->flags & TUPLE_IS_INSTR) {
            tagSYM *sym = (tagSYM *)((char *)((char *&)tlsContext.registers) + 0x89e4);
            if (Tuple::FindSrcRegInterf(t, sym))
                return 1;
            if (t->kind == KIND_LABEL)
                return 0;
            if (Tuple::FindDstRegInterf(t, sym))
                return 0;
        }
        t = t->next;
    }
    return 0;
}
