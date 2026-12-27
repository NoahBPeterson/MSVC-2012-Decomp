// build: ltcg /O2 /Oy-
// hash.obj: records that writing one symbol makes the value of another stale.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)
#include "valuehash.h"
#include "context.h"

// Where a walk over the bits of a vector stands.
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

extern const unsigned __int64 BIT_clear_masks[];
tagBV *BvAllocPbv(tagMEMPOOL pool);
void HshUpdateKillVectors(tagSYM *sym);

// SbvNextEx (bitvect.obj, bitvect/iterate.cpp) as the whole program's build sees it.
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

// The helpers below are the texts of the bitvect.obj functions, which the original has in line here.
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
    unsigned __int64 bits = pos->remaining;
    unsigned long low = (unsigned long)bits, high = (unsigned long)(bits >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining = bits & BIT_clear_masks[bit & 63];
    } else
        bit = ~0UL;
    return bit;
}

// SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->firstFreeNode[pool];
    if (node) {
        State()->firstFreeNode[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        State()->firstFreeNode[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->lastFreeNode[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvAddNode: a new node behind `prev`, or in front.
static __forceinline tagSBV *AddNode(tagBV *bv, tagSBV *prev)
{
    tagSBV *node = AllocateNode(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// SbvSetBit.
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
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
}

// SbvFreeList: the nodes of a vector go back to its pool.
static __forceinline void FreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (State()->firstFreeNode[pool])
            State()->lastFreeNode[pool]->next = bv->head;
        else
            State()->firstFreeNode[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                State()->lastFreeNode[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// How a vector gets its new nodes: with SbvAlloc and SbvAddNode in line, or called.
struct InLine {
    static __forceinline tagSBV *Alloc(tagBV *bv) { return AllocateNode(bv); }
    static __forceinline tagSBV *Add(tagBV *bv, tagSBV *prev) { return AddNode(bv, prev); }
};
struct Called {
    static __forceinline tagSBV *Alloc(tagBV *bv) { return SbvAlloc(bv); }
    static __forceinline tagSBV *Add(tagBV *bv, tagSBV *prev) { return SbvAddNode(bv, prev); }
};

// SbvCopy: the old nodes are used first.
template<class Nodes> static __forceinline void Copy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = Nodes::Add(dst, prev);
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

// SbvOr.
template<class Nodes> static __forceinline void Or(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        Copy<Nodes>(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit < base) {
            link = &p->next;
            p = *link;
        } else {
            if (p->firstBit > base) {
                tagSBV *node = Nodes::Alloc(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
            link = &p->next;
            p = *link;
        }
    } while (p);
    while (s) {
        tagSBV *node = Nodes::Alloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

// Writing `owner` kills the value `sym`.  With the first value that `owner` kills beside others, the kill vector of
// all stores through pointers is put together again.
// @ 0x100d85a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,39,40,41,42,43,44,45,46,47,48,49,50,56,52,53,54,55,62,70,71,72,29,30,31,32,33,34,35,36,37,38,102,51,57,58,83,84,85,86,87,88,59,60,61,63,82,79,80,81~,64,74,75,76,77,78,73,96,95,94~,65,66,67,68,69,97,98,99,100,101,89,90,91,92,93,103,104/105,106,107,108,109,110,111,112,113,114; counts entry=10000000 fill L9#1=3089879/6910121 L15#1=7806783/2193217 L22#1=7763039/2236961 L24#1=7747513/15526 @71=15495 @72=7732018 @69=7732018 @70=37164981 @99=15495 @100=7732018 @97=258821 @98=129151477; prio _item$1#4 last; prio _end$1#3 last; prio base$1#2 last; prio prev$1 27; prio _end$1#3 70; prio _pos$2#1 last; prio _item$1#2 last; prio _pool$1#3 last; prio _end$1#1 last; prio _item$1#4 70; prio _state$1#2 last; reg _item$1#4 edx; reg t1705#1 ecx; lines docs/forced/100d85a0.txt
void HshInsertKill(tagSYM *owner, tagSYM *sym)
{
    KillNode *kill = (KillNode *)getmem(0xc, sizeof(KillNode));
    kill->sym = sym;
    kill->next = owner->kills;
    owner->kills = kill;
    kill->owner = owner;
    kill->nextKiller = sym->killedBy;
    sym->killedBy = kill;
    if (!sym->killVector) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0xc);
        bv->pool = 0xc;
        sym->killVector = bv;
        SetBit(bv, sym->id);
    }
    if (!owner->killVector) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0xc);
        bv->pool = 0xc;
        owner->killVector = bv;
        SbvSetBit(bv, owner->id);
    }
    HshUpdateKillVectors(sym);
    if (State()->tls_eab8)
        return;
    if (!State()->tls_e2a4)
        return;
    FreeList(State()->tls_e2a4);
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(((tagBV **)&State()->tls_ebfc)[0], &pos); bit != ~0UL; bit = SbvNextEx(0, &pos))
        Or<InLine>(State()->tls_e2a4, State()->aliasSets[bit]);
    for (unsigned long bit = SbvNextEx(((tagBV **)&State()->tls_ebfc)[1], &pos); bit != ~0UL; bit = NextBit(&pos))
        Or<Called>(State()->tls_e2a4, State()->aliasSets[bit]);
}
