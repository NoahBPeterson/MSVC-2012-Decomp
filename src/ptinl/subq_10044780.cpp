// Closing the remainder entry selection: mark every block the entries reach,
// duplicate the blocks shared with the inlinee and renumber (ptinl.obj).
#include "tuple.h"

struct tagBV;
struct tagSYM {
    char field_0[0x35];
    unsigned char subcls;           // 0x35
};
struct tagBLOCKLIST {
    struct tagBLOCK *block;         // 0x00
    tagBLOCKLIST *next;             // 0x04
    int field_8;                    // 0x08
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    void *preds;                    // 0x08
    int succs;                      // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0xa8 - 0x24];
    tagBV *reach;                   // 0xa8
    char field_ac[0xb8 - 0xac];
    int number;                     // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    void *field_4;                  // 0x04
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0xe4 - 0xc];
    unsigned field_e4;              // 0xe4
};

extern __declspec(thread) int tls_dd30;       // set while blocks are inlined
extern __declspec(thread) int tls_1073c;      // set in a build that uses a profile

void LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void LgFindReachableGraph(tagFLOWGRAPH *graph);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *sym, int number);
void __fastcall PtInlDupInlineeBlock(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlFixDupBlockFlow(tagFUNC *func, tagBLOCK *block);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
char *getmem(unsigned pool, unsigned size);

static __forceinline unsigned char Subclass(tagSYM *sym)
{
    unsigned char subcls = sym->subcls;
    __assume(sym != 0);
    return subcls;
}

static __forceinline int IsUncondBranch(Tuple *t)
{
    if (t->field_3c != 0 || t->opcode == 0x54d)
        return 0;
    unsigned op = t->opcode;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 1;
    return 0;
}

static __forceinline int ReachesAny(tagBLOCK *b, tagBLOCKLIST *list)
{
    for (tagBLOCKLIST *l = list; l != 0; l = l->next)
        if (FbvTestBit(b->reach, l->block->number) != 0)
            return 1;
    return 0;
}

// @ 0x10044780 forced 0,9,10,11,12,18,19,13,17,2,3,4,5,6,7,8,1,16~,14,15,21,22,23,24,34,25,26,20/29,30,31,32,33,27,28; counts entry=100000 fill L7#1=10/1; speed off; frame align pad; reg t424 ecx
void __fastcall PtInlDoRemainderClosure(tagFUNC *f, tagBLOCKLIST *list)
{
    tagBLOCK *b;
    tagBLOCKLIST *dups = 0;
    tagBLOCKLIST *d;

    f->graph->last->flags |= 2;
    for (b = f->graph->last; b != 0; b = b->prev) {
        unsigned fl = b->flags;
        if ((fl & 2) != 0 || !ReachesAny(b, list))
            continue;
        Tuple *last;
        b->flags = fl | 2;
        if (tls_1073c == 0 && b->succs != 0 && (b->flags & 1) != 0) {
            d = (tagBLOCKLIST *)getmem(8, sizeof(tagBLOCKLIST));
            d->block = b;
            d->next = dups;
            dups = d;
        }
        last = b->last->prev;
        if (tls_dd30 == 0 && (f->field_e4 & 0x10000000) == 0 && last->kind == 0x11 &&
            IsUncondBranch(last) && last->src->kind == 4 &&
            Subclass((tagSYM *)last->src->sym) == 'G' && b->next != 0)
            b->next->flags |= 2;
    }
    if (dups != 0) {
        LgFreeReachInfoGraph(f->graph);
        for (d = dups; d != 0; d = d->next)
            PtInlDupInlineeBlock(f, d->block);
        for (d = dups; d != 0; d = d->next)
            PtInlFixDupBlockFlow(f, d->block);
        FgNumberBlocksHelper(f->graph, f->symbol, 1);
        LgFindReachableGraph(f->graph);
    }
}


