// Interface sets (PAS) and their bit-vector pairs.
#include "internal.h"

struct tagPASBVPAIR {
    unsigned field_0;
    tagBV *field_4;
    tagPASBVPAIR *next;
};

// @ 0x101cca10 exact
tagPASBVPAIR *ItfFindPasBvPairByPas(tagPASBVPAIR *list, unsigned pas)
{
    for (; list && list->field_0 != pas; list = list->next)
        ;
    return list;
}

// @ 0x101cc610 exact
tagSYM *GetSymWithOffset(tagSYM *sym, long offset)
{
    tagSYM *s = sym->root;
    for (;;) {
        if (!s)
            return sym;
        if (s->offset == (unsigned)offset)
            return s;
        s = (tagSYM *)s->field_10;
    }
}
