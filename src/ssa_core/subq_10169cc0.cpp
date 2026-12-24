// build: /O2
// Propagate one variable through the iterated dominance frontier.
#include "tuple.h"
#include <intrin.h>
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
// The SSA passes address these fields from the compiler state at TLS + 8.
struct ThreadState {
    char field_0[0x1f4];
    WorkPool work;
    char field_208[0x448 - 0x208];
    VectorPools vectors;
    char field_67c[0x11464 - 0x448 - sizeof(VectorPools)];
    tagBV *symbols;
    tagBV *filteredSymbols;
    char field_1146c[0x114e4 - 0x1146c];
    tagBLOCK **byNumber;
    char field_114e8[8];
    unsigned phiCount;
};
extern __declspec(thread) ThreadState tls_8;

// The list link occupies eight bytes, rounded up to a 16-byte pool slot.
static __forceinline SSABLKLIST *NewWorkItem(ThreadState *state)
{
    const unsigned bytes = 16;
    unsigned space = state->work.spareRemaining;
    if (space >= bytes) {
        char *p = state->work.spare;
        state->work.spare += bytes;
        state->work.spareRemaining = space - bytes;
        return (SSABLKLIST *)p;
    }
    space = state->work.remaining;
    if (space >= bytes) {
        char *p = state->work.cursor;
        state->work.cursor += bytes;
        state->work.remaining = space - bytes;
        return (SSABLKLIST *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (state->work.remaining > 4096 - sizeof(pool) - bytes) {
        page->next = state->work.pools->next;
        state->work.pools->next = page;
        state->work.spareRemaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        state->work.spare = p + bytes;
    } else {
        page->next = state->work.pools;
        state->work.pools = page;
        state->work.spare = state->work.cursor;
        state->work.spareRemaining = state->work.remaining;
        state->work.cursor = p;
        state->work.remaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        state->work.cursor += bytes;
    }
    return (SSABLKLIST *)p;
}

// Sparse vector traversal and refill follow SsaConstructIDF.
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};

// The lowest bit left in the node's word, taken out of it.
static __forceinline unsigned long TakeBit(tagSBVNEXTPOS *pos)
{
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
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
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    
    return TakeBit(pos);
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(ThreadState *state, tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = state->vectors.first[pool];
    if (node) {
        state->vectors.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        state->vectors.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->vectors.last[pool] = end;
        end->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void SetBit(ThreadState *state, tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = AllocateNode(state, bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline tagBV *NewVector(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

// @ 0x10169cc0 open 80% regalloc: the source looks whole; with frame align on and branch counts for it and its inlined helpers the frame is the original's (0x3c) and about 20 instructions of 392 are of another kind, but block order and most registers still differ
void SsaInsertVirtualDominanceFrontier(tagOPTRENAME *rn, tagBLOCK *b, int kind)
{
    SSABLKLIST *cur = 0, *pending = 0;
    tagBLOCK *x = b;
    unsigned long n = rn->bitIndex;
    do {
        if (x->df) {
            tagSBVNEXTPOS pos;
            for (unsigned long bit = SbvFirst(x->df, &pos); bit != ~0UL; bit = SbvNext(&pos)) {
                unsigned long first = n & ~63UL, slot = n & 63;
                ThreadState *state = &tls_8;
                __assume(state != 0);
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
                tagSBV *p = set->head;
                while (p && p->firstBit < first)
                    p = p->next;
                if (p && p->firstBit == first && (p->bits & BIT_masks[slot]))
                    continue;

                // Large code-phi sites also collect the affected symbol numbers.
                if (kind == 4 && y->field_98 >= 500 && rn->instruction->opcode == 0x4fc) {
                    tagSYM *sym = rn->instruction->sym;
                    if (!(sym->flags9 & 2)) {
                        if (!state->symbols) {
                            state->symbols = NewVector(SymbolPool);
                            state->filteredSymbols = NewVector(SymbolPool);
                        }
                        SbvSetBit(state->symbols, sym->number);
                        if (!(sym->flagsA & 0x80))
                            SbvSetBit(state->filteredSymbols, sym->number);
                    }
                }
                SetBit(state, set, n);
                ++state->phiCount;
                if (y->phiMark != (((b->number | (n << 14)) << 2) | kind)) {
                    SSABLKLIST *node = NewWorkItem(state);
                    node->block = y;
                    node->next = pending;
                    pending = node;
                    y->phiMark = ((b->number | (n << 14)) << 2) | kind;
                }
            }
        }
        if (cur)
            cur = cur->next;
        if (!cur && pending) {
            cur = pending;
            pending = 0;
        }
        if (cur)
            x = cur->block;
    } while (cur);
}
