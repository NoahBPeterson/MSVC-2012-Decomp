// Global data-flow: the dead and kill sets of the symbols that alias a dead symbol (globdf.obj).
#include <intrin.h>
#pragma intrinsic(_BitScanForward, _ReadWriteBarrier)

// Sparse vectors, as in src/bitvect/storage.h.
typedef unsigned __int64 BitWord;

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;             // 0x00  first bit of the 64 the node stands for
    BitWord bits;                       // 0x04
    tagSBV *next;                       // 0x0c
};

// The position of a scan: the node and what is left of its bits.
struct tagSBVNEXTPOS {
    tagSBV *node;                       // 0x00
    BitWord remaining;                  // 0x04
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;                   // 0x00
        tagBV *nextFree;                // 0x00  on the free list
    };
    signed char pool;                   // 0x04
};

struct tagSYMBOL {
    char pad_0[0x28];
    unsigned hash;                      // 0x28
};

struct FESymMapEntry {
    FESymMapEntry *next;                // 0x00
    tagSYMBOL *sym;                     // 0x04
    void *beSym;                        // 0x08
    unsigned pasIndex;                  // 0x0c
};

// An entry of the PAS table: 0x64 bytes, 32 to a block, after a header of 0xc bytes.
struct PasEntry {
    char pad_0[4];
    tagSYMBOL *symbol;                  // 0x04
    char pad_8[8];
    PasEntry *next;                     // 0x10
    char pad_14[0xc];
    unsigned number;                    // 0x20  its bit in the PAS sets
    char pad_24[0x40];
};
struct PasBlock {
    char header[0xc];
    PasEntry entries[32];
};
struct PasTable {
    char pad_0[4];
    PasBlock **blocks;                  // 0x04
};

// The free nodes and vectors of each pool.
struct VectorPools {
    tagSBV *firstFree[47];
    tagSBV *lastFree[47];
    tagBV *freeVectors[47];
};

// The compiler's thread block.
struct ThreadState {
    char pad_0[0x450];
    VectorPools pools;                  // 0x450
    char pad_684[0x858 - 0x684];
    FESymMapEntry *symbols[0x400];      // 0x858
    char pad_1858[0xe2a0 - 0x1858];
    tagBV **killSets;                   // 0xe2a0
    char pad_e2a4[0xebc8 - 0xe2a4];
    tagBV **aliasSets;                  // 0xebc8
    char pad_ebcc[0xec14 - 0xebcc];
    tagBV *deadSymbols;                 // 0xec14
    char pad_ec18[0x11534 - 0xec18];
    PasTable *pasTable;                 // 0x11534
};
extern __declspec(thread) ThreadState tls_0;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
char *__fastcall getmem(unsigned pool, unsigned size);

// The lowest bit of the scan's word, taken out of it.
static __forceinline unsigned long TakeBit(tagSBVNEXTPOS *pos)
{
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit, index;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (_BitScanForward(&bit, word)) {
        bit += base;
        __assume(bit < 64);
        index = pos->node->firstBit;
        _ReadWriteBarrier();            // keeps the read apart from the addition
        index += bit;
        pos->remaining &= BIT_clear_masks[index & 63];
    } else {
        index = ~0UL;
    }
    return index;
}

// SbvNextEx (bitvect.obj, bitvect/iterate.cpp), inlined.
static __forceinline unsigned long NextBit(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    return TakeBit(pos);
}

// The same out of line, as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    return NextBit(bv, pos);
}

// SbvFreeList, inlined: the nodes go to the end of their pool's free list.
static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        VectorPools *pools = &tls_0.pools;
        int pool = bv->pool;
        if (pools->firstFree[pool])
            pools->lastFree[pool]->next = bv->head;
        else
            pools->firstFree[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                pools->lastFree[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// SbvAlloc, inlined: a refill takes ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_0.pools.firstFree[pool];
    if (node) {
        tls_0.pools.firstFree[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        tls_0.pools.firstFree[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.pools.lastFree[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvGetOrAddNode, inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = AllocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// SbvOr, inlined.
static __forceinline void OrInline(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *d = *link;
    tagSBV *s = src->head;
    while (d) {
        if (!s)
            return;
        if (d->firstBit >= s->firstBit) {
            if (d->firstBit == s->firstBit) {
                d->bits |= s->bits;
                s = s->next;
            } else {
                tagSBV *node = SbvAlloc(dst);
                node->firstBit = s->firstBit;
                node->next = d;
                *link = node;
                d = node;
                d->bits |= s->bits;
                s = s->next;
            }
        }
        link = &d->next;
        d = *link;
    }
    while (s) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

static __forceinline FESymMapEntry *FindSymbol(tagSYMBOL *symbol)
{
    FESymMapEntry *entry = tls_0.symbols[symbol->hash & 0x3ff];
    while (entry) {
        if (entry->sym == symbol)
            return entry;
        entry = entry->next;
    }
    return entry;
}

// SSGetPASIndex, inlined: 0 for a symbol without an index.
static __forceinline unsigned PasIndexOf(tagSYMBOL *symbol)
{
    FESymMapEntry *entry = FindSymbol(symbol);
    if (entry)
        return entry->pasIndex;
    return 0;
}

static __forceinline PasEntry *PasEntryOf(unsigned index)
{
    PasBlock *block = tls_0.pasTable->blocks[index >> 5];
    __assume(block != 0);
    return &block->entries[index & 31];
}

static __forceinline tagBV *AliasSet(unsigned index)
{
    tagBV **sets = tls_0.aliasSets;
    __assume(sets != 0);
    return sets[index];
}

static __forceinline tagBV **KillSets(ThreadState *state)
{
    __assume(state != 0);
    return state->killSets;
}

static __forceinline tagBV *KillSet(unsigned index)
{
    return KillSets(&tls_0)[index];
}

// @ 0x1014c640 open 91% regalloc: closer than the figure says: with OrInline spelled as SbvOr in bitvect/bulk.cpp (`base` and `current` in locals, `do ... while (p)`) and the lines of docs/forced/1014c640.txt the registers and stack slots agree; without the lines that spelling is 90%, so the source here is the older one. Left there: (1) after the inlined SbvOr the original loads the inner scan's node back into esi before the join with the path of a missing kill set, ours after it; neither the guessed counts, prio, reg nor other spellings of NextBit moved it; (2) block order, not searched yet: the original has a second copy of `p->bits |= s->bits; s = s->next` after the new node, which c2 may make by itself in the right order
#pragma optimize("t", on)
void __fastcall GdfUpdateDeadKillForAliasedSyms()
{
    tagSBVNEXTPOS pos;
    tagSBVNEXTPOS inner;                // never given a start: it goes on from the last scan if a set is missing
    tagBV *set = BvAllocPbv(MEMPOOL_GLOBAL);
    set->pool = MEMPOOL_GLOBAL;
    unsigned bit = SbvNextEx(tls_0.deadSymbols, &pos);
    while (bit != ~0u) {
        PasEntry *entry = PasEntryOf(bit);
        ReturnList(set);
        PasEntry *e = entry;
        do {
            SetBit(set, e->number);
            e = e->next;
        } while (e);
        unsigned index = PasIndexOf(entry->symbol);
        if (AliasSet(index)) {
            for (unsigned a = NextBit(AliasSet(index), &inner); a != ~0u; a = NextBit(0, &inner)) {
                if (KillSet(a)) {
                    _ReadWriteBarrier();        // the original reads the table again
                    OrInline(KillSet(a), set);
                }
            }
        }
        bit = NextBit(0, &pos);
    }
    SbvFreeList(set);
    int pool = set->pool;
    set->nextFree = tls_0.pools.freeVectors[pool];
    tls_0.pools.freeVectors[pool] = set;
}
#pragma optimize("", on)
