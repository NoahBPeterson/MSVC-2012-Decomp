#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[2];
    unsigned char flags_b;
    char field_c[0x30];
    int uses;
    int field_40;
    unsigned char flags_44;
};

// 1 when no result of an instruction is a pointer that is still needed.
// @ 0x101acad0 forced 0,7,8,10,11,1,2,3,4,5,6,9
int WpaBUInstrHasNoAlivePtrResults(Tuple *t)
{
    for (Tuple *d = t->dst; d; d = d->next) {
        if (!((1 << d->kind) & 6))
            return 0;
        tagSYM *sym = d->sym;
        if (sym->storage != 3)
            return 0;
        if ((sym->flags_b & 0x20) && ((sym->flags_44 & 2) || sym->uses))
            return 0;
    }
    return 1;
}
