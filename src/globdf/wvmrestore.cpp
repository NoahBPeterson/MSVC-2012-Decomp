// Reconstruct the per-symbol definitions before the second pass over the tuple list.
#include "flowblocks.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    void *definition;
    char field_1c[0x40];
    Tuple *candidate;
    unsigned short flags;
    unsigned short field_62;
};
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymbolTable {
    char field_0[0x10];
    SymbolPage *pages;
};
struct tagINTR_INFO {
    __int64 attributes;
    char field_8[0x10];
};

extern __declspec(thread) SymbolTable *tls_11534;
extern __declspec(thread) int tls_123f4;
extern const tagINTR_INFO Intrin_attrs[];
int MscCanCSEIntrin(unsigned short, Tuple *);
int MscWantToCSEIntrin(Tuple *);
int SduTreeQuerySideEffect(Tuple *);
void sub_101c2c80(Tuple *, Tuple *);

static __forceinline bool IsRegOrSym(Tuple *op)
{
    return ((1u << (op->kind & 31)) & 6) != 0;
}

// @ 0x1009b9d0 open 89% layout: page and tuple walks are cold in the original, c2 drops the frame and keeps the second intrinsic argument
void GdfWvmRestoreSdsu(tagFUNC *func)
{
    if (!tls_123f4)
        return;
    for (SymbolPage *page = tls_11534->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind != 0x10) {
                sym->candidate = 0;
                sym->flags &= ~3;
            }
        }
    }
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x553) {
            unsigned short id = t->intrinNum;
            if (((Intrin_attrs[id].attributes & 0x40) || MscCanCSEIntrin(id, t)) &&
                MscWantToCSEIntrin(t) && (unsigned)(id - 0xba5) <= 2) {
                Tuple *dst = t->dst;
                tagSYM *sym = dst->sym;
                if ((!IsRegOrSym(dst) || !sym->definition) && !(sym->flags & 2) &&
                    !SduTreeQuerySideEffect(t)) {
                    if (!sym->candidate)
                        sym->candidate = t;
                    else if (Tuple::CmpInstrs(t, sym->candidate))
                        sym->flags |= 2;
                    continue;
                }
            }
        }
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (IsRegOrSym(dst) && !dst->sym->definition)
                dst->sym->flags |= 2;
        }
    }
    sub_101c2c80(func->graph->first->marker, func->graph->last->last);
}
