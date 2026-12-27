// build: ltcg /O2
// GdfCalcAvail (globdf.obj): solve available expressions forwards over [first, last]. Blocks that are
// the target of a back arc inside a reducible loop start from "everything" on the source side first;
// then the sets are iterated until nothing changes. The 2012 build inlines the updater and the
// data-flow equation, and parts of the sparse bit-vector library with them.
#include "context.h"

typedef unsigned __int64 BitWord;
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union {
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
struct tagBESYMTAB {
    unsigned long nextKey;                  // +0
    char pad_4[0x40];
};

// The original addresses the thread's state from +8 of the thread block at some places and from the block's start at
// others. A read through this checked pointer gives the first form, a plain tlsContext the second.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagEDGE {
    tagEDGE *next_succ;                    // 0x00
    tagEDGE *next_pred;                    // 0x04
    struct tagBLOCK *src;                  // 0x08
    struct tagBLOCK *dst;                  // 0x0c
};

struct tagGDFBLK {
    tagBV *liveIn;                         // 0x00
    tagBV *liveGen;                        // 0x04
    tagBV *liveKill;                       // 0x08
    tagBV *liveOut;                        // 0x0c
    tagBV *deadIn;                         // 0x10
    tagBV *deadGen;                        // 0x14
    tagBV *deadKill;                       // 0x18
    tagBV *deadOut;                        // 0x1c
    tagBV *availGen;                       // 0x20
    tagBV *availKill;                      // 0x24
    tagBV *availAltered;                   // 0x28
    tagBV *availIn;                        // 0x2c
    tagBV *availOut;                       // 0x30
    tagBV *field_58;                       // 0x34
    tagBV *loopAvailIn;                    // 0x38
    tagBV *loopAvailOut;                   // 0x3c
    tagBV *field_64;                       // 0x40
    tagBV *field_68;                       // 0x44
};

struct tagLOOP {
    char pad_0[0x4c];
    unsigned flags;                        // 0x4c
};

struct tagBLOCK {
    tagBLOCK *next;                        // 0x00
    tagBLOCK *prev;                        // 0x04
    tagEDGE *preds;                        // 0x08
    tagEDGE *succs;                        // 0x0c
    char field_10[8];                      // 0x10
    unsigned flags;                        // 0x18
    char field_1c[8];                      // 0x1c
    tagGDFBLK g;                           // 0x24
    char pad_6c[0xac - 0x6c];               // 0x6c
    tagLOOP *loop;                         // 0xac
    char pad_b0[0xb8 - 0xb0];               // 0xb0
    int number;                            // 0xb8
};

#define GB(b) (&(b)->g)
#define GNF_SHARE_IN 0x100000

extern const BitWord BIT_masks[];

// ---- sparse bit vectors: the callees' bodies as in src/bitvect, which the link-time build of the original knew ----

__declspec(noinline) tagSBV *__fastcall SbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *insertAfter(tagBV *bv, tagSBV *prev, tagSBV *node)
{
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

__declspec(noinline) tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *prev)
{
    return insertAfter(bv, prev, SbvAlloc(bv));
}

__declspec(noinline) void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        bv->head = node->next;

    node->next = 0;
    if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = node;
    else
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node;
    (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
}

__declspec(noinline) void __fastcall SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

__declspec(noinline) void __fastcall SbvCopy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

__declspec(noinline) void __fastcall SbvAnd(tagBV *dst, tagBV *src)
{
    tagSBV *b = src->head;
    tagSBV *a = dst->head;
    if (!b) {
        SbvFreeList(dst);
        return;
    }
    while (a) {
        if (!b) {
            while (a) {
                tagSBV *next = a->next;
                SbvFreeNode(dst, a);
                a = next;
            }
            return;
        }
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        tagSBV *next;
        if (left == right) {
            a->bits &= b->bits;
            next = a->next;
            if (!a->bits)
                SbvFreeNode(dst, a);
            b = b->next;
        } else if (left < right) {
            next = a->next;
            SbvFreeNode(dst, a);
        } else {
            next = a;
            b = b->next;
        }
        a = next;
    }
}

__declspec(noinline) void __fastcall SbvSetAll(tagBV *bv, unsigned long count)
{
    unsigned long words = (count + 63) >> 6;
    tagSBV *node = bv->head;
    tagSBV *prev = 0;
    unsigned long first = 0;
    if (words > 1) {
        --words;
        do {
            if (!node)
                node = insertAfter(bv, prev, SbvAlloc(bv));
            node->bits = ~BitWord(0);
            node->firstBit = first;
            first += 64;
            prev = node;
            node = node->next;
        } while (--words);
    }
    if (first < count) {
        if (!node)
            node = insertAfter(bv, prev, SbvAlloc(bv));
        node->firstBit = first;
        do {
            node->bits |= BIT_masks[first & 63];
        } while (++first < count);
    }
}

// ---- inline copies for the sites the original's profile inlined ----
// `Site` numbers the copies of one helper, so that each has a profile of its own in docs/forced/100d5210.txt.

static __forceinline tagBV *BvAllocPbvInl(tagMEMPOOL pool)
{
    tagBV *set = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
    if (set) {
        (*(VectorPools *)State()->firstFreeNode).vectors[pool] = set->nextFree;
        set->head = 0;
    } else {
        set = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    return set;
}

template <int Site>
static __forceinline void SbvMinusInl(tagBV *dst, tagBV *src)
{
    tagSBV *kept = dst->head;
    tagSBV *removed = src->head;
    while (kept && removed) {
        unsigned long removedBase = removed->firstBit;
        unsigned long keptBase = kept->firstBit;
        if (keptBase < removedBase) {
            kept = kept->next;
        } else if (keptBase > removedBase) {
            removed = removed->next;
        } else {
            kept->bits &= ~removed->bits;
            removed = removed->next;
            if (!kept->bits) {
                tagSBV *emptied = kept;
                kept = kept->next;
                SbvFreeNode(dst, emptied);
            } else {
                kept = kept->next;
            }
        }
    }
}

template <int Site>
static __forceinline tagSBV *AllocNodeInl(tagBV *bv)
{
    int nodePool = bv->pool;
    tagSBV *fresh = (*(VectorPools *)State()->firstFreeNode).first[nodePool];
    if (fresh) {
        (*(VectorPools *)State()->firstFreeNode).first[nodePool] = fresh->next;
    } else {
        fresh = (tagSBV *)getmem(nodePool, 10 * sizeof(tagSBV));
        tagSBV *end = fresh + 9;
        tagSBV *item = fresh + 1;
        (*(VectorPools *)State()->firstFreeNode).first[nodePool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)State()->firstFreeNode).last[nodePool] = end;
        end->next = 0;
    }
    fresh->firstBit = 0;
    fresh->next = 0;
    fresh->bits = 0;
    return fresh;
}

template <int Site>
static __forceinline void SbvFreeNodeInl(tagBV *bv, tagSBV *freed)
{
    int freePool = bv->pool;
    tagSBV *before = bv->head;
    while (before && before->next != freed)
        before = before->next;
    if (before)
        before->next = freed->next;
    else
        bv->head = freed->next;

    freed->next = 0;
    if ((*(VectorPools *)State()->firstFreeNode).first[freePool])
        (*(VectorPools *)State()->firstFreeNode).last[freePool]->next = freed;
    else
        (*(VectorPools *)State()->firstFreeNode).first[freePool] = freed;
    (*(VectorPools *)State()->firstFreeNode).last[freePool] = freed;
}

// The original has these two steps of the copy in line at some sites and as calls at others.
template <int Site>
struct AddInline {
    static __forceinline tagSBV *add(tagBV *bv, tagSBV *prev) { return insertAfter(bv, prev, AllocNodeInl<Site>(bv)); }
};
struct AddCalled {
    static __forceinline tagSBV *add(tagBV *bv, tagSBV *prev) { return SbvAddNode(bv, prev); }
};
template <int Site>
struct FreeInline {
    static __forceinline void release(tagBV *bv, tagSBV *node) { SbvFreeNodeInl<Site>(bv, node); }
};
struct FreeCalled {
    static __forceinline void release(tagBV *bv, tagSBV *node) { SbvFreeNode(bv, node); }
};

template <class Add, class Free>
static __forceinline void SbvCopyInl(tagBV *dst, tagBV *src)
{
    tagSBV *from = src->head;
    tagSBV *to = dst->head;
    tagSBV *newest = to;
    while (from) {
        if (to) {
            newest = to;
            to = to->next;
        } else {
            newest = Add::add(dst, newest);
        }
        newest->firstBit = from->firstBit;
        newest->bits = from->bits;
        from = from->next;
    }
    while (to) {
        tagSBV *next = to->next;
        Free::release(dst, to);
        to = next;
    }
}

template <int Site>
static __forceinline void SbvOrInl(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *entry = *link;
    tagSBV *added = src->head;
    do {
        if (!added)
            return;
        unsigned long base = added->firstBit;
        unsigned long entryBase = entry->firstBit;
        if (entryBase >= base) {
            if (entryBase > base) {
                tagSBV *made = SbvAlloc(dst);
                made->next = entry;
                made->firstBit = base;
                *link = made;
                entry = made;
            }
            entry->bits |= added->bits;
            added = added->next;
        }
        link = &entry->next;
        entry = *link;
    } while (entry);
    while (added) {
        tagSBV *made = SbvAlloc(dst);
        made->firstBit = added->firstBit;
        made->bits = added->bits;
        *link = made;
        added = added->next;
        link = &made->next;
    }
}

static __forceinline unsigned char SbvCmpInl(tagBV *a, tagBV *b)
{
    tagSBV *other = b->head;
    for (tagSBV *mine = a->head; mine; mine = mine->next) {
        if (!other || mine->firstBit != other->firstBit || mine->bits != other->bits)
            return 0;
        other = other->next;
    }
    if (other)
        return 0;
    return 1;
}

static __forceinline void SbvFreeListInl(tagBV *bv)
{
    if (bv->head) {
        int listPool = bv->pool;
        if ((*(VectorPools *)State()->firstFreeNode).first[listPool])
            (*(VectorPools *)State()->firstFreeNode).last[listPool]->next = bv->head;
        else
            (*(VectorPools *)State()->firstFreeNode).first[listPool] = bv->head;
        for (tagSBV *tail = bv->head; tail; tail = tail->next) {
            if (!tail->next) {
                (*(VectorPools *)State()->firstFreeNode).last[listPool] = tail;
                break;
            }
        }
        bv->head = 0;
    }
}

// The data-flow equation: once an earlier block has changed, the caller no longer needs a copy of
// the old set for comparison.
static __forceinline void SbvCalcDataFlow(tagBV *out, tagBV *gen, tagBV *in, tagBV *kill,
                                          unsigned char *changed)
{
    if (!*changed) {
        int pool = out->pool;
        tagBV *old = BvAllocPbvInl((tagMEMPOOL)pool);
        old->pool = pool;
        SbvCopyInl<AddInline<1>, FreeCalled>(old, out);
        SbvCopyInl<AddCalled, FreeInline<1> >(out, in);
        SbvMinusInl<1>(out, kill);
        SbvOrInl<1>(out, gen);
        if (!SbvCmpInl(out, old))
            *changed = 1;
        else
            *changed = 0;
        SbvFreeListInl(old);
        pool = old->pool;
        old->nextFree = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = old;
    } else {
        SbvCopyInl<AddInline<2>, FreeInline<2> >(out, in);
        SbvMinusInl<2>(out, kill);
        SbvOrInl<2>(out, gen);
    }
}

// in = intersection of the predecessors' out sets (the first one copied), out = gen | (in - kill).
static __forceinline void GdfUpdateAvail(tagBLOCK *block, unsigned char *changed)
{
    tagGDFBLK *g = GB(block);
    tagEDGE *e = block->preds;

    if (e && !(block->flags & GNF_SHARE_IN)) {
        SbvCopy(g->availIn, GB(e->src)->availOut);
        for (e = e->next_pred; e; e = e->next_pred)
            SbvAnd(g->availIn, GB(e->src)->availOut);
    }
    SbvCalcDataFlow(g->availOut, g->availGen, g->availIn, g->availKill, changed);
}

// @ 0x100d5210 forced 0,1,2,135,3,4,5,6,7,8,9,10,11,12,13,14,122,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,80,98,99,131,132,133,134~,35,36,37,38,39,40,41,42,43,44~,70,71,72,73,74,75,125,126,127,128,129,130,76,91,92,93,94,95,96,146,147,144,145,117,118,119,120,121,149,150,78,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,100,101,124,81,82,83,84,85,86,90,88,89,106,107,108,109,110,111,112,113,114,115,116,151,143,136,137,138,139,140,148,79,142,105,97,141,77,15,16,17,18,19,87,123,69,102/152,104,103~; lines docs/forced/100d5210.txt
void __fastcall GdfCalcAvail(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *b;
    tagEDGE *e;
    unsigned char changed;

    tagBLOCK *end = last->next;
    for (b = first; b != end; b = b->next) {
        if (b->loop && !(b->loop->flags & 1)) {
            for (e = b->succs; e; e = e->next_succ) {
                if (b->number >= e->dst->number) {
                    SbvSetAll(GB(b)->availOut, State()->symtab->nextKey);
                    break;
                }
            }
        }
    }
    do {
        changed = 0;
        tagBLOCK *stop = last->next;            // read again in every round, as the original does
        for (b = first; b != stop; b = b->next)
            GdfUpdateAvail(b, &changed);
    } while (changed);
}
