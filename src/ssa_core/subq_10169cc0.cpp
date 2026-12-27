// build: /O2
// Propagate one variable through the iterated dominance frontier.
#include "tuple.h"
#include <intrin.h>
#include "context.h"
#pragma intrinsic(_BitScanForward)
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)

// Sparse vectors have a 16-byte node with a four-byte-aligned mask (bitvect/storage.h).
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern const BitWord BIT_clear_masks[];

struct tagSYM {
    char field_0[9];
    unsigned char flags9, flagsA;
    char field_b[0x20 - 0xb];
    unsigned long number;
};
struct tagOPTRENAME {
    char field_0[8];
    Tuple *instruction;
    unsigned long bitIndex;
};

struct tagBLOCK {
    char field_0[0x6c];
    tagBV *df;
    char field_70[0x14];
    tagBV *phiCode;
    tagBV *phiAliased;
    tagBV *phiAliasedHsh;
    tagBV *phiMachOps;
    char field_94[4];
    int field_98;
    char field_9c[0xb8 - 0x9c];
    unsigned number;
    char field_bc[0xc];
    unsigned phiMark;
};
struct SSABLKLIST {
    tagBLOCK *block;
    SSABLKLIST *next;
};

enum tagMEMPOOL : int { PhiPool = 0x17, SymbolPool = 0x1b };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

struct pool {
    pool *next;
    unsigned size;
};
class MEMALLO {
public:
    static pool *GetPool();
};

struct WorkPool {
    pool *pools;
    char *cursor;
    unsigned remaining;
    char *spare;
    unsigned spareRemaining;
};

// The address is never null; saying so gives the original's lea for it.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// The list link occupies eight bytes, rounded up to a 16-byte pool slot.
static __forceinline SSABLKLIST *NewWorkItem()
{
    const unsigned bytes = 16;
    CContext *state = State();
    unsigned space = ((WorkPool &)state->pools[0x7d]).spareRemaining;
    if (space >= bytes) {
        char *p = ((WorkPool &)state->pools[0x7d]).spare;
        ((WorkPool &)state->pools[0x7d]).spare += bytes;
        ((WorkPool &)state->pools[0x7d]).spareRemaining = space - bytes;
        return (SSABLKLIST *)p;
    }
    space = ((WorkPool &)state->pools[0x7d]).remaining;
    if (space >= bytes) {
        char *p = ((WorkPool &)state->pools[0x7d]).cursor;
        ((WorkPool &)state->pools[0x7d]).cursor += bytes;
        ((WorkPool &)state->pools[0x7d]).remaining = space - bytes;
        return (SSABLKLIST *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p;
    if (((WorkPool &)state->pools[0x7d]).remaining > 4096 - sizeof(pool) - bytes) {
        p = (char *)(page + 1);
        page->next = ((WorkPool &)state->pools[0x7d]).pools->next;
        ((WorkPool &)state->pools[0x7d]).pools->next = page;
        ((WorkPool &)state->pools[0x7d]).spareRemaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((WorkPool &)state->pools[0x7d]).spare = p + bytes;
    } else {
        page->next = ((WorkPool &)state->pools[0x7d]).pools;
        ((WorkPool &)state->pools[0x7d]).spareRemaining = ((WorkPool &)state->pools[0x7d]).remaining;
        ((WorkPool &)state->pools[0x7d]).pools = page;
        ((WorkPool &)state->pools[0x7d]).spare = ((WorkPool &)state->pools[0x7d]).cursor;
        p = (char *)(page + 1);
        ((WorkPool &)state->pools[0x7d]).cursor = p;
        ((WorkPool &)state->pools[0x7d]).remaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((WorkPool &)state->pools[0x7d]).cursor += bytes;
    }
    return (SSABLKLIST *)p;
}

// Sparse vector traversal and refill follow SsaConstructIDF.
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};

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
        index = pos->node->firstBit;
        index += bit;
        pos->remaining &= BIT_clear_masks[index & 63];
    } else {
        index = ~0UL;
    }
    return index;
}

// The scan's next node, when the word is used up. False at the end of the vector.
static __forceinline bool HasBits(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return false;
        pos->node = pos->node->next;
        if (!pos->node)
            return false;
        pos->remaining = pos->node->bits;
    }
    return true;
}

static __forceinline unsigned long SbvFirst(tagBV *bv, tagSBVNEXTPOS *pos)
{
    pos->node = bv->head;
    if (pos->node)
        pos->remaining = pos->node->bits;
    else
        pos->remaining = 0;
    return TakeBit(pos);
}

static __forceinline unsigned long SbvNext(tagSBVNEXTPOS *pos)
{
    unsigned long index;
    if (HasBits(pos))
        index = TakeBit(pos);
    else
        index = ~0UL;
    return index;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)State()->firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)State()->firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)State()->firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)State()->firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvGetOrAddNode, inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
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

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// SbvTestBit, inlined.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline bool TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return false;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline tagBV *NewVector(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

// @ 0x10169cc0 forced 0,1,2,3,6,7,4,5,8,9,10,11,12,13,14,15,16,17,54,18,53~,19,20,21,22,23,24,25,26,27,28,55,56,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,45,46,47,62,57,48,49,50,51,52,44,72,58,59,60,61,63,69,64,65,66,67,68,70,71,81,80,73,74,75,76,77,78/79,82,83,84; lines docs/forced/10169cc0.txt
void SsaInsertVirtualDominanceFrontier(tagOPTRENAME *rn, tagBLOCK *b, int kind)
{
    unsigned long n = rn->bitIndex;                 // first: the original stores it before the two list heads
    SSABLKLIST *cur = 0, *pending = 0;
    tagBLOCK *x = b;
    for (;;) {
        if (x->df) {
            tagSBVNEXTPOS pos;
            for (unsigned long bit = SbvFirst(x->df, &pos); bit != ~0UL; bit = SbvNext(&pos)) {
                CContext *state = State();
                tagBLOCK *y = state->byNumber[bit];
                tagBV *set;
                if (kind == 1)
                    set = y->phiAliased;
                else if (kind == 2)
                    set = y->phiAliasedHsh;
                else if (kind == 4)
                    set = y->phiCode;
                else
                    set = y->phiMachOps;
                if (!set) {
                    set = NewVector(PhiPool);
                    if (kind == 1)
                        y->phiAliased = set;
                    else if (kind == 2)
                        y->phiAliasedHsh = set;
                    else if (kind == 4)
                        y->phiCode = set;
                    else
                        y->phiMachOps = set;
                }
                if (TestBit(set, n))
                    continue;

                // Large code-phi sites also collect the affected symbol numbers.
                if (kind == 4 && y->field_98 >= 500 && rn->instruction->opcode == 0x4fc) {
                    tagSYM *sym = rn->instruction->sym;
                    if (!(sym->flags9 & 2)) {
                        if (!state->activeSymbols) {
                            state->activeSymbols = NewVector(SymbolPool);
                            state->filteredSymbols = NewVector(SymbolPool);
                        }
                        SbvSetBit(state->activeSymbols, sym->number);
                        if (!(sym->flagsA & 0x80))
                            SbvSetBit(state->filteredSymbols, sym->number);
                    }
                }
                SetBit(set, n);
                ++((unsigned &)state->phiCount);
                if (y->phiMark != (((b->number | (n << 14)) << 2) | kind)) {
                    SSABLKLIST *node = NewWorkItem();
                    node->block = y;
                    node->next = pending;
                    pending = node;
                    y->phiMark = ((b->number | (n << 14)) << 2) | kind;
                }
            }
        }
        if (cur)
            cur = cur->next;
        if (cur) {
            x = cur->block;
            continue;
        }
        if (pending) {
            cur = pending;
            pending = 0;
            x = cur->block;
        }
        if (!cur)
            break;
    }
}
