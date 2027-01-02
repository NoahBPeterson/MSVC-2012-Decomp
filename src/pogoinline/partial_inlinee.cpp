// build: ltcg /Ob1
// Splits a function into the hot part that partial inlining copies into its callers and the remainder.
#include "partial_inline.h"

POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
int PogoBranchInverted(Tuple *);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
int PogoInlineRmdrPathTooShort(tagFLOWGRAPH *, tagBLOCK *, int);
void GrInitUnvisited(tagGRAPH *);
void GrInitUnvisited2(tagGRAPH *);
tagBLOCKLIST *PogoInlineFindRmdrEntries(tagFLOWGRAPH *, tagPOGODATASET *, tagBV *, tagBV *);
tagBLOCKLIST *PogoInlinePruneRmdr(tagFLOWGRAPH *, tagBV *, tagBV *, tagBLOCKLIST *);
void PogoInlineMarkDirectSubstParams(tagFUNC *, tagPOGODATASET *, tagBV *);
int PtInlThwartedTup(tagFUNC *, Tuple *, int *);
tagPOGOBRANCHINFO *PogoLookupBranchInfo(tagPROBEINFO *);
tagBLOCK *PogoInlinePickFromWorklist(tagBLOCKLIST **);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagBLOCKLIST *, ValidateNoWorkerWrite> g_103fa220;
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)

// Takes an item from the free list, or a new one from the pool.
template <class T> __declspec(noinline) T *MscListNew(int, T **freeList)
{
    T *item;
    if (freeList && *freeList) {
        item = *freeList;
        *freeList = item->next;
        memset(item, 0, sizeof(T));
    } else
        item = (T *)getmem(30, sizeof(T));
    return item;
}
// A second caller, so that the free list stays an argument.
tagBLOCKLIST *NewBlockItem(tagBLOCKLIST **freeList) { return MscListNew<tagBLOCKLIST>(8, freeList); }

template <class T> static __forceinline void ReleaseList(T *list, T **freeList)
{
    T *item = list;
    while (list) {
        T *old = *freeList;
        T **link = &list->next;
        list = *link;
        *link = old;
        *freeList = item;
        item = list;
    }
}
CHECKED_READ(number)
CHECKED_READ(site)
CHECKED_READ(id)

// Marked in inline2.cpp; the linker needs to see here that it does not keep the address of the list.
__declspec(noinline) tagBLOCK *PogoInlinePickFromWorklist(tagBLOCKLIST **list)
{
    tagBLOCKLIST *previous = 0;
    for (tagBLOCKLIST *item = *list; item; item = item->next) {
        if (!(item->block->flags & BLOCK_INLINED)) {
            tagBLOCK *block = item->block;
            if (previous)
                previous->next = item->next;
            else
                *list = item->next;
            item->next = g_103fa220.value;
            g_103fa220.value = item;
            return block;
        }
        previous = item;
    }
    return 0;
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline bool IsConditional(Tuple *branch)
{
    if (branch->field_3c)
        return true;
    unsigned op = branch->opcode;
    return op == OP_BRANCH || (op > 0x5bb && !IsExtendedBranch(op));
}
static __forceinline unsigned FirstCounter(tagPROBEINFO *info)
{
    __assume(info != 0);
    return Read_id(info) + Read_site(&info->branch) * 2;
}

// The block that branch counter `number` counts the entries of; 0 stands for the entry block.
static __forceinline tagBLOCK *Search(tagBLOCK *block, unsigned number)
{
    do {
        if (!number && block->number_u == 1) {
            return block;
        }
        Tuple *branch = block->last->prev;
        if (branch->kind != KIND_BRANCH || !IsConditional(branch))
            continue;
        tagPROBEINFO *info = branch->probe;
        unsigned first = FirstCounter(info);
        int swapped = PogoGetBranchStatus(info) == PBS_INVERTED;
        swapped = PogoBranchInverted(branch) != swapped;
        tagARC *taken;
        tagARC *notTaken;
        tagARC *arc;
        if (number == first + 1) {
            FgTakenNotTaken(block, &taken, &notTaken);
            arc = swapped ? taken : notTaken;
        } else if (number == first) {
            FgTakenNotTaken(block, &taken, &notTaken);
            arc = swapped ? notTaken : taken;
        } else
            continue;
        if (arc) {
            return arc->destination;
        }
    } while (block = block->next);
    return 0;
}

// @ 0x102105f0 forced prio _entry$1 last; reg _entry$1 eax; shrinkwrap off
tagBLOCK *PogoInlineEntryBlockFromBranchNum(tagBLOCK *block, unsigned number)
{
    tagBLOCK *entry = 0;
    if (block)
        entry = Search(block, number);
    return entry;
}

// Marks the blocks that run more often than `limit`, and collects the counters of the branches that leave them.
// @ 0x10210c20 forced frame align on
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *graph, tagBLOCK *block, __int64 limit, int depth, tagBV *edges, int *ends)
{
    if (!(block->flags & BLOCK_INLINED)) {
        block->flags |= BLOCK_INLINED;
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut) {
            if ((!block->succs || block->succs->nextOut) && block->count > limit && arc->count <= limit
                && !((BlockEnd *)block->field_24)->kind && !FbvTestBit(block->dominators_a8, Read_number(arc->destination))
                && !PogoInlineRmdrPathTooShort(graph, arc->destination, depth)) {
                tagPROBEINFO *info = ((BlockEnd *)block->field_24)->branch;
                __assume(info != 0);
                unsigned first = info->id + info->branch.site * 2;
                __assume(first != 0);
                int next = arc->destination == block->next;
                __assume(next >= 0);
                SbvSetBit(edges, first + next);
            } else if (!PogoInlineMarkPtInlBlocks(graph, arc->destination, limit, depth, edges, ends))
                return 0;
        }
        *ends |= ((BlockEnd *)block->field_24)->kind == 4;
    }
    return 1;
}

static __forceinline int Walk(tagFUNC *func, tagBLOCK *block, tagBV *edges, tagBV *reached, tagBLOCKLIST *&worklist, int &calls)
{
    do {
        if (!block->inInlinee) {
            block->inInlinee = 1;
            for (Tuple *t = block->first->next; t != block->last; t = t->next)
                if ((t->flags & TUPLE_IS_INSTR) && PtInlThwartedTup(func, t, &calls)) {
                    return 1;
                }
            tagBLOCK *skipped = 0;
            Tuple *branch = block->last->prev;
            if (branch->kind == KIND_BRANCH && IsConditional(branch) && branch->probe) {
                tagPROBEINFO *probe = branch->probe;
                tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
                if (info) {
                    unsigned first = FirstCounter(probe);
                    int swapped = info->status == PBS_INVERTED;
                    swapped = PogoBranchInverted(branch) != swapped;
                    tagARC *taken;
                    tagARC *notTaken;
                    tagARC *arc = 0;
                    if (SbvTestBit(edges, first + 1)) {
                        FgTakenNotTaken(block, &taken, &notTaken);
                        arc = swapped ? taken : notTaken;
                    } else if (SbvTestBit(edges, first)) {
                        FgTakenNotTaken(block, &taken, &notTaken);
                        arc = swapped ? notTaken : taken;
                    }
                    if (arc) {
                        skipped = arc->destination;
                        FbvSetBit(reached, skipped->number);
                    }
                }
            }
            for (tagARC *arc = block->succs; arc; arc = arc->nextOut) {
                tagBLOCK *sink = arc->destination;
                if (sink != skipped) {
                    tagBLOCKLIST *item = MscListNew<tagBLOCKLIST>(8, &g_103fa220.value);
                    item->next = worklist;
                    item->block = sink;
                    worklist = item;
                }
            }
        }
        block = PogoInlinePickFromWorklist(&worklist);
    } while (block);
    return 0;
}
// Whether something on the way that stays inlined keeps the function from being split.
// @ 0x10211c00 forced prio _thwarted$1 last; reg _thwarted$1 eax; prio ?g_103fa220.value@@3PAUtagBLOCKLIST@@A$1 first; frame align pad
int PogoInlineThwartedPath(tagFUNC *func, tagBLOCK *block, tagBV *edges, tagBV *reached)
{
    int calls = 0;
    tagBLOCKLIST *worklist = 0;
    int thwarted = 0;
    if (block)
        thwarted = Walk(func, block, edges, reached, worklist, calls);
    ReleaseList(worklist, &g_103fa220.value);
    return thwarted;
}
