// build: ltcg
// Finding the defining symbol in a block. The whole-program link knows that Tuple::FindDstSym leaves edx (the symbol)
// alone; the body below is the real FindDstSym (tuple/finddstsym.cpp, 0x10069360), which does the same.
#include "context.h"
enum { KIND_BLOCK = 0x19, TUPLE_IS_INSTR = 1 };
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    int type;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *FindProperDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **, int);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base == sym->base && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

int __fastcall ItfPartialInterfSymLeaf(tagSYM *, Tuple *);
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x101e7540 exact
Tuple * __fastcall Tuple::FindProperDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **, int)
{
    int left = 0x7fffffff;
    for (Tuple *p = t->prev; p; p = p->prev) {
        unsigned char kind = p->kind;
        __assume(kind != 0);                        // invented: keeps `sym` in the register it arrives in
        if (kind == KIND_BLOCK)
            break;
        if (p->flags & TUPLE_IS_INSTR) {
            if (FindDstSym(p, sym))
                return p;
            CContext *state = &tlsContext;
            __assume(state != 0);
            if (!state->optimizing || FWvmSafe.value)
                break;
            for (Tuple *dst = p->dst; dst; dst = dst->next)
                if (ItfPartialInterfSymLeaf(sym, dst))
                    return 0;
        }
        if (--left == 0)
            break;
    }
    return 0;
}
