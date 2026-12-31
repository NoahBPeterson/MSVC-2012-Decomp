// build: ltcg
// Gives an intrinsic's results to the call that takes its place, and removes the intrinsic.
#include "tuple.h"
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *def;
};
void Opaque(const void *);
// Stand-in: the real one does not read its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int) { Opaque(t); }
// Stand-in: like the real one, it leaves its second argument where it was.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (Tuple *t = sym->uses; t; t = t->next)
        t->sym = sym;
    sym->def = def;
}
// Says whether the leaf is a symbol or a register that has a single definition.
static __forceinline int HasDef(Tuple *leaf)
{
    int found = 1 << leaf->kind & 6;
    if (found) {
        if (leaf->sym->def)
            found = 1;
        else
            found = 0;
    }
    return found;
}
// @ 0x101f3f90 forced 0,1,2,3,5,4,6,7,8
void WvmReplaceIntrinsic(Tuple *t, Tuple *call)
{
    call->dst = t->dst;
    t->src = 0;
    t->dst = 0;
    for (Tuple *dst = call->dst; dst; dst = dst->next) {
        if (HasDef(dst)) {
            if (((int *)dst->sym->uses)[4])
                SymSetSyDef(dst->sym, call);
            else
                dst->sym->def = call;
        }
    }
    Tuple::Remove(t, 0);
}
