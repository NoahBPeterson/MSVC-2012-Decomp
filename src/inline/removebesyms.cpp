// build: ltcg
// Freeing the instructions of an inlinee together with the symbols that only it uses.
#include "inl_b226.h"

struct tagENTRY {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagFUNC {
    int field_0;
    int field_4;
    tagENTRY **entry;                                   // 0x08
};
struct CondVar {
    CondVar *next;
    tagSYM *sym;
};
struct TLSSTATE {                                       // from 0x20 on, where the link puts it
    char field_20[0xdb4c - 0x20];
    CondVar *condVars;                                  // 0xdb4c
    char field_db50[0xdccc - 0xdb50];
    tagFUNC *func;                                      // 0xdccc  the function whose tuples are freed
    char field_dcd0[0x1073c - 0xdcd0];
    int pogo;                                           // 0x1073c
};
extern __declspec(thread) TLSSTATE tls_20;

void SymFree(tagSYM *sym);

// The body for the link, which sees from it that the search leaves ecx (the symbol) alone.
__declspec(noinline) int SymIsEHCondVar(tagSYM *sym)
{
    for (CondVar *item = tls_20.condVars; item; item = item->next)
        if (item->sym == sym)
            return 1;
    return 0;
}

static __forceinline bool IsLocal(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    return kind != 0x10 && (kind == 5 || kind == 4 || kind == 3 || kind == 6);
}
static __forceinline bool IsLocalDst(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    return kind == 3 || kind == 4 || (kind != 0x10 && (kind == 5 || kind == 6));
}
static __forceinline void FreeDeeperDst(tagSYM *sym, int depth)
{
    if (IsLocalDst(sym) && !SymIsEHCondVar(sym)) {
        tagSYM *base = sym->base;
        if (base->depth == 0 || base->depth > depth)
            SymFree(base);
    }
}
static __forceinline void FreeDeeper(tagSYM *sym, int depth)
{
    if (IsLocal(sym) && !SymIsEHCondVar(sym)) {
        tagSYM *base = sym->base;
        if (base->depth == 0 || base->depth > depth)
            SymFree(base);
    }
}

// @ 0x1018e810 forced 0,1,2,3,4,5,10,11,13,14,15,16,17,18,28,29,30,31,34,35,36,19,20,21,22,23,24,25,27,6,7,8,9,26,12/32,33; shrinkwrap off
void RemoveBESyms(tagFUNC *func, int depth)
{
    Tuple *next;
    for (Tuple *t = (*func->entry)->first; t; t = next) {
        next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (KindIs(dst, 6))
                    FreeDeeperDst(dst->sym, depth);
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindIn(src, 0xc))
                    FreeDeeper(src->sym, depth);
            }
        }
        if (t->kind != KIND_LABEL) {
            tagFUNC *save = tls_20.func;
            if (tls_20.pogo == 2 && (t->flags & TUPLE_IS_INSTR))
                t->call = 0;
            tls_20.func = func;
            Tuple::Free(t);
            tls_20.func = save;
        }
    }
}
