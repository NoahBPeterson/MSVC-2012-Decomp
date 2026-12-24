// PtInlDoInlineeClosure from ptinl.obj: mark (flag 1) the blocks reachable from blk that belong to
// the inlinee, following fall-through-like gotos to 'G' labels into the next block.
// The shape follows the 2005 reference source (MSVC-2005-Decomp c2/ptinl.c) with the 2012
// field offsets and opcode ranges from this binary.
#include "tuple.h"

struct tagARC {
    tagARC *nextOutgoing;                   // 0x00
    tagARC *nextIncoming;                   // 0x04
    tagBLOCK *source;                       // 0x08
    tagBLOCK *sink;                         // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                         // 0x00
    tagBLOCK *prev;                         // 0x04
    tagARC *incoming;                       // 0x08
    tagARC *outgoing;                       // 0x0c
    char field_10[8];                       // 0x10
    unsigned flags;                         // 0x18
    Tuple *first;                           // 0x1c
    Tuple *end;                             // 0x20
};
struct FlowGraph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;                       // 0x08
    char field_c[0xd8];
    unsigned flags, flags2;                 // 0xe4, 0xe8
};
extern __declspec(thread) int tls_dd30;           // whether the inlinee stream is being processed
extern __declspec(thread) tagFUNC *tls_dccc;      // the function being compiled

struct tagSYM {
    char field_0[0x35];
    unsigned char field_35;                            // subcls
};

enum { TK_BRANCH = 0x11, TK_CODEADDR = 4 };

#define IsGoto(t) ((t)->kind == TK_BRANCH && !(t)->field_3c && (t)->opcode != 0x54d && ((unsigned)(t)->opcode <= 0x5bb || (unsigned)(t)->opcode >= 0x71d \
    || (t)->opcode == 0x627 || (t)->opcode == 0x63f || (t)->opcode == 0x6ae || (t)->opcode == 0x6af))

static __forceinline unsigned char SymbolClass(tagSYM *sym)
{
    unsigned char subclass = sym->field_35;
    __assume(sym != 0);
    return subclass;
}

// @ 0x1017e2c0 forced 0,1,2,4,5,6,7,8,9,10,13,3,14,15,16,25,17,18,19,26,11,12/20,21,22,23,24; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg t291 ecx
void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *blk)
{
    while (blk != 0) {
        unsigned flags = blk->flags;
        if ((flags & 1) != 0)
            return;
        if ((flags & 2) != 0 && blk != f->graph->first->next)
            return;
        blk->flags = flags | 1;
        for (tagARC *e = blk->outgoing; e != 0; e = e->nextOutgoing)
            PtInlDoInlineeClosure(f, e->sink);
        Tuple *last = blk->end->prev;
        if (tls_dd30 == 0)
            return;
        if ((tls_dccc->flags & 0x10000000) != 0)
            return;
        if (!IsGoto(last))
            return;
        if (last->src->kind != TK_CODEADDR)
            return;
        if (SymbolClass(last->src->sym) != 'G')
            return;
        blk = blk->next;
    }
}
