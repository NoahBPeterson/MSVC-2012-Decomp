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
struct TLSSTATE {
    char field_0[0xdccc];
    tagFUNC *func;                                      // 0xdccc  the function whose tuples are freed
    char field_dcd0[0x1073c - 0xdcd0];
    int pogo;                                           // 0x1073c
};
extern __declspec(thread) TLSSTATE tls_0;

int SymIsEHCondVar(tagSYM *sym);
void SymFree(tagSYM *sym);

static __forceinline bool IsLocal(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    return kind != 0x10 && (kind == 5 || kind == 4 || kind == 3 || kind == 6);
}
static __forceinline void FreeDeeper(tagSYM *sym, int depth)
{
    if (IsLocal(sym) && !SymIsEHCondVar(sym)) {
        tagSYM *base = sym->base;
        if (base->depth == 0 || base->depth > depth)
            SymFree(base);
    }
}

// @ 0x1018e810 open 92% other: whole body, not tuned yet: registers and block order
void RemoveBESyms(tagFUNC *func, int depth)
{
    Tuple *next;
    for (Tuple *t = (*func->entry)->first; t; t = next) {
        next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (IsReg(dst))
                    FreeDeeper(dst->sym, depth);
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindIn(src->kind, 0xc))
                    FreeDeeper(src->sym, depth);
            }
        }
        if (t->kind != KIND_LABEL) {
            tagFUNC *save = tls_0.func;
            if (tls_0.pogo == 2 && (t->flags & TUPLE_IS_INSTR))
                t->call = 0;
            tls_0.func = func;
            Tuple::Free(t);
            tls_0.func = save;
        }
    }
}
