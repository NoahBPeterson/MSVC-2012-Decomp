// Building the symbol sets of the aggregate PAS indexes (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct AggList *tls_ecd8;
extern __declspec(thread) void **tls_ebf0;      // per index: list of symbols
extern __declspec(thread) tagBV **tls_ebf4;     // per index: bit vector

typedef unsigned __int64 BitWord;

struct AggList {
    AggList *next;
    unsigned field_4;       // PAS index
    tagBV *field_8;         // PAS indexes folded into it
};

struct SymNode {
    SymNode *next;
    struct AggSym *sym;
};

struct AggSym {
    char pad_0[8];
    unsigned char kind_8;
};

struct tagBV {
    BitWord *words;
    unsigned pool : 8;
    unsigned bitCount : 24;
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(unsigned pool);
tagBV *__fastcall FbvInit(tagBV *bv, unsigned pool, unsigned long bits);
unsigned long __fastcall SbvNext(tagBV *bv);

// A separate function in the source: the original does not share the load of the table between the two reads.
static __forceinline SymNode *SymListOf(unsigned i)
{
    return (SymNode *)tls_ebf0[i];
}

static __forceinline void AddSymUnique(SymNode *&list, AggSym *sym)
{
    SymNode *q;
    for (q = list; q; q = q->next) {
        if (q->sym == sym)
            return;
    }
    SymNode *add = (SymNode *)getmem(0, 8);
    add->sym = sym;
    add->next = list;
    list = add;
}

// @ 0x100e1a00 open 84% regalloc: the original keeps the bit index in ebx and spills the list node, symbol and list head to the frame (n/sym/list at -4/-8/-0xc); this build gives ebx to the list node and spills the bit index. The original also loads the symbol-list table twice without sharing the load.
void __fastcall ItfConstructAggregatePasSets(unsigned bits)
{
    AggList *agg;
    unsigned index;
    unsigned long bit;
    SymNode *list, *n, *q;
    AggSym *sym;

    for (agg = tls_ecd8; agg; agg = agg->next) {
        index = agg->field_4;
        if (!tls_ebf4[index])
            tls_ebf4[index] = FbvInit(BvAllocPbv(1), 1, bits);
        for (bit = SbvNext(agg->field_8); bit != (unsigned long)-1; bit = SbvNext(0)) {
            list = SymListOf(index);
            for (n = SymListOf(bit); n; n = n->next) {
                sym = n->sym;
                if (sym->kind_8 == 10 || sym->kind_8 == 11)
                    continue;
                AddSymUnique(list, sym);
            }
            tls_ebf0[index] = list;
            if (tls_ebf4[bit]) {
                unsigned words = (tls_ebf4[bit]->bitCount + 63) >> 6;
                BitWord *dst = tls_ebf4[index]->words;
                BitWord *src = tls_ebf4[bit]->words;
                do {
                    *dst++ |= *src++;
                } while (--words);
            }
        }
    }
}
