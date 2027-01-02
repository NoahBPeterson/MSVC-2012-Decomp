#include "decls.h"

// @ 0x101d25b0 exact
struct SdsuSym {
    char field_0[0x18];             // 0
    void *field_18;                 // 0x18
};

Tuple *__fastcall LurFindSdsuUseInstr(tagBLOCK *b, Tuple *c, Tuple **d)
{
    Tuple *end = b->last;
    for (Tuple *t = b->first->next; t != end; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *u = t->src; u; u = u->next) {
            unsigned mask = 1u << u->kind;
            if (!(mask & 6))
                continue;
            SdsuSym *sym = (SdsuSym *)u->field_24;
            if (!sym->field_18)
                continue;
            if (LurSymsEqual((tagSYM *)((char *)sym), (tagSYM *)((char *)c->field_24))) {
                *d = t;
                return u;
            }
        }
    }
    *d = 0;
    return 0;
}
