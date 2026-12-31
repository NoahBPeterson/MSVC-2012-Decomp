// build: ltcg
// MscTupListFindSym (misc.obj). The whole-program link knows that Tuple::FindSrcSym and Tuple::FindDstSym leave edx
// (the symbol) alone, so sym stays in edx over both calls; the bodies below are the real ones
// (tuple/findsrcsym.cpp 0x10060880, tuple/finddstsym.cpp 0x10069360), which do the same.
#include "symbol.h"
#include "tuple.h"

enum { };

__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base_p == sym->base_p && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base_p == sym->base_p && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// The first instruction of the list that reads or writes sym.
// @ 0x101d6ca0 exact
Tuple *__fastcall MscTupListFindSym(Tuple *list, tagSYM *sym)
{
    Tuple *p;
    for (p = list; p; p = p->next) {
        if ((p->flags & TUPLE_IS_INSTR) && (Tuple::FindSrcSym(p, sym) || Tuple::FindDstSym(p, sym)))
            break;
    }
    return p;
}
