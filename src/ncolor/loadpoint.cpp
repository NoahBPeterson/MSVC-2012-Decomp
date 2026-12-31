// build: ltcg
// FindSrcSym and FindDstSym (tuple/findsrcsym.cpp, tuple/finddstsym.cpp) leave the symbol in edx.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

enum { };

__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1u << (leaf->kind & 31)) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1u << (leaf->kind & 31)) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base == sym->base && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// Stop at a block boundary, the upper bound, or an instruction mentioning the symbol.
// @ 0x100c99d0 forced 0,7,1,2,8,3,4,5,6
unsigned __fastcall NColLoadPoint(unsigned from, unsigned to, tagSYM *sym)
{
    Tuple *t = tlsContext.tuples[from];
    // Read the parameter once before the loop, staying in edx over both calls.
    tagSYM *volatile &argument = sym;
    tagSYM *search = argument;
    for (;;) {
        unsigned char k = t->kind;
        if (k == 0x19 || ((1u << k) & 0xa0000) || from >= to)
            return from;
        if ((t->flags & TUPLE_IS_INSTR) && (Tuple::FindSrcSym(t, search) || Tuple::FindDstSym(t, search)))
            return from;
        t = t->next;
        ++from;
    }
}
