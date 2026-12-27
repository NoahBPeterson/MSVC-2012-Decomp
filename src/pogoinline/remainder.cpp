// build: /Zc:wchar_t-
// The entries of the hot part of a partly inlined function, and what may stay behind as its remainder.
#include "partial_inline.h"

#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    void *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
struct PartialEntry {
    unsigned branch;                                    // ~0 ends the record
    unsigned count;
};
struct tagPGDPARTIALINLINEESRECORD {
    int field_0;
    int field_4;
    PartialEntry entries[1];
};
struct ModuleProfile { void *database; };
struct tagMOD {
    char field_0[0x2f0];
    ModuleProfile *profile;                             // 0x2f0
};
struct TLSSTATE { char field_0[0xdc48]; unsigned long blocks; };
extern __declspec(thread) TLSSTATE tls_8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagBLOCKLIST *, ValidateNoWorkerWrite> g_103fa220;

unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
void FbvMinus(tagBV *, tagBV *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
tagBLOCK *FgFindBlockInGraph(tagFLOWGRAPH *, int);
__declspec(noreturn) void assert(const unsigned short *, int);
int PogoGetProfileCount(unsigned, __int64 *);
int PogoInlineBadRmdrBlock(tagBLOCK *);
void PogoInlinePruneArcsFromShape(tagBLOCK *, tagBV *);
tagBLOCK *PogoInlineEntryBlockFromBranchNum(tagBLOCK *, unsigned);
tagBLOCKLIST *PogoInlineAddEntryBlock(tagBLOCKLIST *, tagBV *, tagBLOCK *, long, unsigned long *);
extern "C" __declspec(dllimport) void *__stdcall PogoDbLookupId(unsigned long, unsigned long, void *);
extern "C" __declspec(dllimport) tagPGDPARTIALINLINEESRECORD *__stdcall PogoDbReadPartialInlinees(void *);

// Whether the part below `block` holds at most `limit` tuples or a block that may not leave the function.
// @ 0x10211480 exact
int PogoInlineRmdrPathTooShort(tagFLOWGRAPH *graph, tagBLOCK *block, int limit)
{
    int tuples = 0;
    tagFBVNEXTPOS pos;
    for (int number = FbvNextEx(block->dominated, &pos); number != -1; number = FbvNextEx(0, &pos)) {
        if (number >= (int)block->number)
            block = FgFindBlock2(number, block);
        else
            block = FgFindBlockInGraph(graph, number);
        if (!block)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogoinline.c", 0x68e);
        if (PogoInlineBadRmdrBlock(block))
            return 1;
        tuples += block->end->tuples;
    }
    return tuples <= limit;
}

template <class T> static __forceinline void ReleaseNext(T *&link, T *&freeList)
{
    T *item = link;
    T *next = item->next;
    item->next = freeList;
    freeList = item;
    link = next;
}

// Takes the blocks that must stay in the function out of `remainder`, and drops the entries that are no longer in it.
// @ 0x10211320 exact
tagBLOCKLIST *PogoInlinePruneRmdr(tagFLOWGRAPH *graph, tagBV *shape, tagBV *remainder, tagBLOCKLIST *entries)
{
    int changed = 0;
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (!(block->flags & BLOCK_INLINED) && PogoInlineBadRmdrBlock(block)) {
            FbvMinus(remainder, block->dominators);
            changed = 1;
        }
    }
    if (changed) {
        while (entries) {
            tagBLOCK *first = entries->block;
            if (FbvTestBit(remainder, first->number))
                break;
            PogoInlinePruneArcsFromShape(first, shape);
            ReleaseNext(entries, g_103fa220.value);
        }
        for (tagBLOCKLIST *entry = entries; entry && entry->next; entry = entry->next) {
            tagBLOCK *block = entry->next->block;
            if (!FbvTestBit(remainder, block->number)) {
                PogoInlinePruneArcsFromShape(block, shape);
                ReleaseNext(entry->next, g_103fa220.value);
            }
        }
    }
    return entries;
}

// Lists the blocks where any inlined copy of the function starts, with how often.
static __forceinline __int64 ProfileCount(unsigned number)
{
    __int64 count;
    PogoGetProfileCount(number, &count);
    return count;
}
// @ 0x10210360 forced prio _seen$1 last; prio _partial$1 last; prio _total$1 last; prio _list$1 last; prio t286 last; reg t277 eax; frame align pad
void PogoInlineDecodeAllEntries(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *total)
{
    tagSYMBOL *sym = func->sym;
    void *record = PogoDbLookupId(sym->id, 0xfffff, sym->module->profile->database);
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    tagBV *seen = FbvCreate((tagMEMPOOL)POOL_LOCAL, state->blocks);
    tagBLOCKLIST *list = 0;
    *total = 0;
    __int64 partial = 0;
    for (tagPGDPARTIALINLINEESRECORD *shape = PogoDbReadPartialInlinees(record); shape; shape = PogoDbReadPartialInlinees(0)) {
        tagBLOCK *first = func->blocks->first;
        for (int i = 0; shape->entries[i].branch != ~0U; i++) {
            tagBLOCK *entry = PogoInlineEntryBlockFromBranchNum(first, shape->entries[i].branch);
            list = PogoInlineAddEntryBlock(list, seen, entry, shape->entries[i].count, total);
            partial += shape->entries[i].count;
        }
    }
    tagBLOCK *first = PogoInlineEntryBlockFromBranchNum(func->blocks->first, 0);
    *entries = PogoInlineAddEntryBlock(list, seen, first, (long)(ProfileCount(0) - partial), total);
    BvFreePbv(seen);
}
