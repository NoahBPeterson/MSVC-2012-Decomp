// Builds the iterated dominance frontier of the blocks in the work list.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

// Sparse vectors, as in src/bitvect/storage.h.
typedef unsigned __int64 BitWord;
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
extern __declspec(thread) VectorPools tls_450;

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

struct tagBLOCK;
struct tagARC {
    tagARC *next;                   // 0x00
    char pad_04[8];
    tagBLOCK *dst;                  // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char pad_04[8];
    tagARC *succs;                  // 0x0c
    char pad_10[8];
    unsigned flags;                 // 0x18
    char pad_1c[0x50];
    tagBV *df;                      // 0x6c
    int nchild;                     // 0x70
    tagBLOCK *idom;                 // 0x74
    char pad_78[0x40];
    int number;                     // 0xb8
};
struct SSABLKLIST {
    tagBLOCK *block;                // 0x00
    SSABLKLIST *next;               // 0x04
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_00[8];
    tagFLOWGRAPH *graph;            // 0x08
};

extern __declspec(thread) tagBLOCK **tls_114d0;             // the work list
extern __declspec(thread) tagBLOCK **tls_114ec;             // the blocks by number
extern __declspec(thread) SSABLKLIST **tls_114f0;           // each block's children in the dominator tree

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

tagSBV *SbvAlloc(tagBV *bv);
// SbvNextEx (bitvect.obj, bitvect/iterate.cpp) as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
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

// SbvNextEx for a vector that is already being read.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base, bit;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (_BitScanForward(&bit, word))
        bit += base;
    else
        bit = ~0UL;
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvSetBit, inlined; ALLOC says whether SbvAlloc was too.
template<bool ALLOC> static __forceinline tagSBV *NodeFor(tagBV *bv, unsigned long bit)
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
    node = ALLOC ? AllocateNode(bv) : SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

template<bool ALLOC> static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = NodeFor<ALLOC>(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// @ 0x1017b3a0 open 94% regalloc: with shrinkwrap off, speed off and counts entry=1000 fill one instruction too many is left: mov edx, [ebp - 0x2c] at the top of the bit loop, the high half of pos.remaining, which the original loads only at the bottom; that load is dead, as edx is written on every path before the next use. No priority, spill, block count, speed setting or spelling of NextBit, of the loop or of the node search removed it; `reg _pos$3#1 ecx` does, but then the high half stays in ecx at the bottom too
void SsaConstructIDF(tagFUNC *func, int count)
{
    tagBLOCK **work = tls_114d0;
    for (int i = 0; i < count; i++) {
        tagBLOCK *block = work[i];
        for (tagARC *arc = block->succs; arc; arc = arc->next) {
            tagBLOCK *to = arc->dst;
            if (to->idom != block && block->df)
                SetBit<true>(block->df, to->number);
        }
        for (SSABLKLIST *child = tls_114f0[block->number]; child && child->block; child = child->next) {
            tagSBVNEXTPOS pos;
            for (unsigned long bit = SbvNextEx(child->block->df, &pos); bit != ~0UL; bit = NextBit(&pos)) {
                tagBLOCK *w = tls_114ec[bit];
                if (w->idom != block && block->df)
                    SetBit<false>(block->df, w->number);
            }
        }
        tagBLOCK *parent = block->idom;
        if (parent && (parent->flags & 1) && parent->nchild) {
            if (--parent->nchild == 0) {
                block->idom->flags &= ~1u;
                work[count++] = block->idom;
            }
        }
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        ;
}
