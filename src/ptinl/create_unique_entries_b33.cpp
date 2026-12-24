// build: ltcg
// PtInlCreateUniqueEntries of ptinl.obj: gives every entry of a partial inlinee's remainder a block of its own.
#include "tuple.h"

struct tagBV;
struct tagARC;
struct tagSYMBOL;
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *incoming;           // 0x08
    tagARC *outgoing;           // 0x0c
    char field_10[8];           // 0x10
    unsigned flags;             // 0x18
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0x84];        // 0x24
    tagBV *field_a8;            // 0xa8
    char field_ac[0xc];         // 0xac
    unsigned long field_b8;     // 0xb8
};
struct tagARC {
    tagARC *nextOut;            // 0x00
    tagARC *nextIn;             // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *destination;      // 0x0c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xd8];
    unsigned field_e4;          // 0xe4
};
struct tagBLOCKLIST {
    tagBLOCK *block;            // 0x00
    tagBLOCKLIST *next;         // 0x04
    int field_8;                // 0x08
};

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);

struct tagGRAPHNODE;
struct tagGRAPHEDGE;

int __fastcall PtInlBlockNotRealRmdrEntry(tagBLOCK *block);
unsigned char __fastcall FgLabelHasFallThrough(Tuple *label);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *at);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *from, tagBLOCK *to, Tuple *last, tagFUNC *func);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);
void __fastcall PtInlRedirect(tagFUNC *func, tagARC *arc, tagBLOCK *block);

// The function proven in src/graph/links.cpp. Its body stands here because the caller keeps the block in ecx across the
// call: the compiler has seen that only eax changes.
__declspec(noinline) tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagARC *arc = ((tagBLOCK *)from)->outgoing; arc; arc = arc->nextOut)
        if (arc->destination == (tagBLOCK *)to)
            return (tagGRAPHEDGE *)arc;
    return 0;
}

// @ 0x1017d5c0 forced 0,1,5,6,7,8,9,10,11,12,16,13,14,15,2,3,4,23,24/25,26,18,19,20,21,22,17; counts entry=1000 fill L3#1=1/1000 L9#1=1000/1; speed off; shrinkwrap off; reg _src$1 ecx; reg _list$1 edx; spill _changed$1
void __fastcall PtInlCreateUniqueEntries(tagFUNC *func, tagBLOCKLIST **list, unsigned long *count)
{
    int changed = 0;
    for (tagBLOCKLIST *entry = *list; entry; entry = entry->next) {
        tagBLOCK *b = entry->block;
        if (PtInlBlockNotRealRmdrEntry(b))
            continue;
        if (!b->incoming || !b->incoming->nextIn)
            continue;
        if (FgLabelHasFallThrough(b->first) && (b->prev->flags & 1)) {
            tagBLOCK *prev = b->prev;
            tagARC *edge = (tagARC *)GrFindEdge((tagGRAPHNODE *)prev, (tagGRAPHNODE *)b);
            changed = 1;
            tagBLOCK *nb = FgSplitBlock(func, prev, b->first);
            nb->flags |= 2;
            PtInlRedirect(func, edge, nb);
            nb->flags |= 0x10;
            FgAddArc(func, nb, b);
            entry->block = nb;
        }
        tagARC *next;
        for (tagARC *arc = b->incoming; arc; arc = next) {
            next = arc->nextIn;
            tagBLOCK *src = arc->source;
            if (!(src->flags & 1))
                continue;
            if (src != b->prev && FgLabelHasFallThrough(b->first)) {
                tagBLOCK *brk = FgBreakFallThrough(b->prev, b, b->prev->last->prev, func);
                if (brk) {
                    brk->flags |= 0x10;
                    if (brk->prev->flags & 1)
                        brk->flags |= 1;
                    if (brk->prev->flags & 2)
                        brk->flags |= 2;
                }
            }
            changed = 1;
            tagBLOCK *nb = FgSplitBlock(func, b->prev, b->first);
            nb->flags |= 2;
            PtInlRedirect(func, arc, nb);
            nb->flags |= 0x10;
            FgAddArc(func, nb, b);
            if (b == entry->block) {
                entry->block = nb;
            } else {
                tagBLOCKLIST *n = (tagBLOCKLIST *)getmem(8, sizeof(*n));
                n->block = nb;
                n->next = *list;
                *list = n;
                (*count)++;
            }
        }
    }
    if (changed) {
        LgFreeReachInfoGraph(func->graph);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        LgFindReachableGraph(func->graph);
    }
}
