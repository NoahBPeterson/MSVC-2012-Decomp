// Removes a call and the instructions that compute its arguments.
// build: ltcg
#include "tuple.h"
struct tagHASH {
    char field_0[0xc];
    Tuple *tup;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    tagHASH *hash;
};
void Opaque(const void *);
// Stand-in: the real one does not read its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int) { Opaque(t); }
// Says whether the leaf is a symbol or a register, and gives its symbol when it is.
static __forceinline int GetSym(Tuple *t, tagSYM **sym)
{
    int kinds = 1 << t->kind & 6;
    if (kinds)
        *sym = t->sym;
    return kinds;
}
// @ 0x10207ce0 exact
void PogoTupRemoveCallAndArgs(Tuple *call)
{
    Tuple *t = call->src->next;
    while (t) {
        tagSYM *sym;
        // The step is inside the test: every argument is a symbol, and one that is not would stop the loop here for good.
        if (GetSym(t, &sym)) {
            Tuple::Remove(sym->def, 0);
            t = t->next;
        }
    }
    Tuple::Remove(call, 0);
}
