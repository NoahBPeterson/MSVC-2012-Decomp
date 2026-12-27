// build: ltcg
// PtInlFinishInlinee (ptinl.obj): partial inlining, the part that stays a function. It makes a new entry for each place
// where the inlined part leaves off, with the call that continues there, and deletes the blocks that nothing keeps.
#include "tuple.h"

enum tagMEMPOOL { POOL_9 = 9 };
enum { KIND_ENTRY = 0x17 };         // the kind of a function's entry instruction

struct tagSYMBOL;
struct tagBV {
    char field_0[4];
    unsigned char pool;             // 0x04
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    char field_8[0x10];
    unsigned flags;                 // 0x18: 1, the block stays in the function
    Tuple *first;                   // 0x1c
};
struct tagBLOCKLIST {
    tagBLOCK *block;                // 0x00
    tagBLOCKLIST *next;             // 0x04
    int field_8;                    // 0x08
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    tagSYMBOL *returnSymbol;        // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};
struct tagSYM {
    char field_0[0x20];
    unsigned number;                // 0x20
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *set, unsigned long bit);
void SbvFree(tagBV *set);
void PtInlFindRemainderParams(tagFUNC *f, tagBLOCKLIST *entries, tagBV *used, tagBV *defined);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *symbol);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
void LgFreeReachInfoGraph(tagFLOWGRAPH *graph);

// The linker keeps one copy of these two and of GrInitUnvisited and GrInitUnvisited2 (graph/unvisited.cpp).
__declspec(noinline) void PtInlClrAllInlineeBlocks(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->first; block; block = block->next)
        block->flags &= ~1;
}
__declspec(noinline) void PtInlClrAllRemainderBlocks(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->first; block; block = block->next)
        block->flags &= ~2;
}
int FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int);
void LgFindReachableGraph(tagFLOWGRAPH *graph);
int PogoInlineDecodeInlineeShape(tagFUNC *f, tagPROBEINFO *probe, tagBLOCKLIST **entries, unsigned long *count);
tagBLOCK *PtInlNewEntryBlock(tagFUNC *f, tagBLOCKLIST *entry);
void PtInlGenCall(tagFUNC *f, tagBLOCK *block, Tuple *call, tagBV *used, tagBV *defined, unsigned long count,
                  unsigned long index, int);
int PtInlFindInRealEntryList(tagBLOCKLIST *entry, tagBLOCKLIST **entries);
void PtInlClearFuncAttribs(tagFUNC *f);
void PtInlDeleteBlock(tagFUNC *f, tagBLOCK *block, Tuple **pending, int);
void PtInlKeepBlock(tagFUNC *f, tagBLOCK *block, Tuple *pending, tagBV *, tagBV *);

// The thread's compiler state, as far as it is used here.
struct ThreadState {
    char field_0[0x1073c];
    int profileMode;                // 0x1073c: 0 none, 2 a profile is used
};
__declspec(thread) ThreadState tls_0;

static __forceinline void SetPool(tagBV *set, unsigned char pool) { set->pool = pool; }

// A stand-in: the real one is in ptinlcodemotion.cpp. The link has to see that it does not keep the addresses it gets,
// so that the slot of `entries` is free again after the call.
__declspec(noinline) void PtInlCodeMotion(tagFUNC *f, tagBLOCKLIST **entries, unsigned long *count)
{
    for (tagBLOCKLIST *e = *entries; e; e = e->next)
        if (e->block == f->graph->first) {
            *entries = e;
            ++*count;
        }
}

// @ 0x1017e380 forced 0,1,2,3,11,13,19,20,21,22,24,25,23,14,17,18/4,5,6,7,8,9,10,12,15,16; frame align pad; reg t346 edx; reg _f$1#1 esi; reg _entry$1 edi; reg _count$1 edi; reg _param$1 ebx; reg _used$1#1 ebx; reg _last$1#1 eax; reg _next$1 eax; order 0 7 < 6
void PtInlFinishInlinee(tagFUNC *f, tagBLOCKLIST *list, unsigned long count, Tuple *call)
{
    tagBLOCKLIST *entry;
    {
        tagBLOCKLIST *entries = list;
        if (tls_0.profileMode == 0)
            PtInlCodeMotion(f, &entries, &count);
        entry = entries;
    }
    tagBV *used = BvAllocPbv(POOL_9);
    SetPool(used, 9);
    tagBV *defined = BvAllocPbv(POOL_9);
    SetPool(defined, 9);
    if (SSGetEEAlwaysPartialInline(f->symbol)) {
        PtInlFindRemainderParams(f, entry, used, defined);
    } else {
        if (f->returnSymbol)
            SbvSetBit(used, SSGetBESym(f->returnSymbol)->number);
        Tuple *start = Tuple::FindNext(f->graph->first->first, KIND_ENTRY);
        for (Tuple *param = start->parameters; param; param = param->next)
            SbvSetBit(used, param->sym->number);
    }
    {
        tagBLOCKLIST *decoded;
        if (tls_0.profileMode == 2) {
            LgFreeReachInfoGraph(f->graph);
            PtInlClrAllInlineeBlocks(f->graph);
            PtInlClrAllRemainderBlocks(f->graph);
            FgNumberBlocksHelper(f->graph, f->symbol, 1);
            LgFindReachableGraph(f->graph);
            decoded = 0;
            unsigned long decodedCount;
            PogoInlineDecodeInlineeShape(f, (tagPROBEINFO *)call->reg, &decoded, &decodedCount);
        }
        int index = 0;
        for (; entry; entry = entry->next, index++) {
            if (tls_0.profileMode == 2) {
                if (decoded == 0)
                    break;
                if (PtInlFindInRealEntryList(entry, &decoded) == 0)
                    continue;
            }
            tagBLOCK *block = PtInlNewEntryBlock(f, entry);
            block->flags |= 1;
            PtInlGenCall(f, block, call, used, defined, count, index, entry->field_8);
        }
    }
    PtInlClearFuncAttribs(f);
    Tuple *&pending = *(Tuple **)&count;   // the slot of an argument that is not needed any more
    tagBLOCK *tail = f->graph->last;
    pending = 0;
    tagBLOCK *last = tail->prev->next;
    for (tagBLOCK *blk = f->graph->first->next; blk != last;) {
        tagBLOCK *next = blk->next;
        if ((blk->flags & 1) == 0) {
            PtInlDeleteBlock(f, blk, &pending, 0);
        } else {
            PtInlKeepBlock(f, blk, pending, 0, 0);
            pending = 0;
        }
        blk = next;
    }
    SbvFree(used);
    SbvFree(defined);
}
