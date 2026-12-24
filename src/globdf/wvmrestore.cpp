// Reconstruct the per-symbol definitions before the second pass over the tuple list.
// build: ltcg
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

struct TlsState {
    char field_0[0x11534];
    SymbolTable *symbols;       // 0x11534
    char field_11538[0x123f4 - 0x11538];
    int restoreSdsu;            // 0x123f4
};
__declspec(thread) TlsState tls_0;
extern const tagINTR_INFO Intrin_attrs[];
int MscWantToCSEIntrin(Tuple *);
int SduTreeQuerySideEffect(Tuple *);
void sub_101c2c80(Tuple *, Tuple *);

template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;

// The body of a callee, so that the link knows here too that it reads one argument. Its own file is misc/intrinsics.cpp.
__declspec(noinline) int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}

// The mask itself comes back, not a yes or no: the original keeps it in a register.
static __forceinline int RegOrSymMask(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(op != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1009b9d0 forced 0,35,1/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34; frame align pad; reg _page$1 ecx
void GdfWvmRestoreSdsu(tagFUNC *func)
{
    if (!tls_0.restoreSdsu)
        return;
    for (SymbolPage *page = tls_0.symbols->pages; page; page = page->next) {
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
            unsigned id = t->intrinNum;
            if (((Intrin_attrs[id].attributes & 0x40) || MscCanCSEIntrin(id, t)) &&
                MscWantToCSEIntrin(t) && id - 0xba5 <= 2) {
                Tuple *dst = t->dst;
                tagSYM *sym = dst->sym;
                if ((!RegOrSymMask(dst) || !sym->definition) && !(sym->flags & 2) &&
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
            if (((1 << dst->kind) & 6) && !dst->sym->definition)
                dst->sym->flags |= 2;
        }
    }
    sub_101c2c80(func->graph->first->marker, func->graph->last->last);
}
