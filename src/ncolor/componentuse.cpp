// The first instruction of a value's component that uses a symbol.
#include "tuple.h"

extern __declspec(thread) Tuple **tls_f654;

// @ 0x100c64d0 forced 0,4,5,1,2,6,8,3,7
Tuple *NColFindFirstComponentUse(tagSYM *sym, unsigned component)
{
    Tuple **table = tls_f654;
    Tuple *end = table[component];
    Tuple *t = table[component - 1]->next;
    for (;;) {
        if (t == end->next)
            return end;
        if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindSrcSym(t, sym))
            return t;
        t = t->next;
    }
}
