// The two data-flow sweeps in Globregs. Each visit unions the sets across
// incident edges. A changed boundary requires recomputing the opposite one.
#include "context.h"
typedef unsigned __int64 BitWord;
enum tagMEMPOOL { REGISTER_POOL = 9 };

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

static __forceinline tagBV *newSet(tagMEMPOOL pool = REGISTER_POOL)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (signed char)pool;
    return bv;
}

static __forceinline tagBV *cloneSet(tagBV *src)
{
    tagBV *bv = newSet((tagMEMPOOL)src->pool);
    SbvCopy(bv, src);
    return bv;
}

static __forceinline void releaseNodes(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *p = bv->head; p; p = p->next) {
            if (!p->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = p;
                break;
            }
        }
        bv->head = 0;
    }
}

void SbvFreeRemaining(tagBV *, tagSBV *);

struct tagBLOCK;
struct Edge {
    Edge *nextOut;
    Edge *nextIn;
    tagBLOCK *from;
    tagBLOCK *to;
};

struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    Edge *in;
    Edge *out;
    char pad_10[0x1c];
    tagBV *gen;
    tagBV *use;
    tagBV *kill;
    tagBV *reachIn;
    tagBV *reachOut;
    char pad_40[8];
    tagBV *liveIn;
    tagBV *liveOut;
};

struct tagFG {
    tagBLOCK *last;
    tagBLOCK *first;
};

struct tagFUNC {
    char pad_0[8];
    tagFG *fg;
};

// SbvAlloc refills the free list in batches of ten and returns the first node.
static __forceinline tagSBV *newNode(tagBV *bv)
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

static __forceinline tagBV *pooledSet(int pool)
{
    tagBV *bv = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
    if (bv) {
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = (signed char)pool;
    return bv;
}

// A copy fills the nodes that dst already has, takes new ones when they run
// out and frees those that are left over. The backward sweep's first copy
// calls SbvAlloc; the copy in the union of edge sets has it inlined.
struct CalledAlloc { static __forceinline tagSBV *node(tagBV *bv) { return SbvAlloc(bv); } };
struct InlineAlloc { static __forceinline tagSBV *node(tagBV *bv) { return newNode(bv); } };
template<class Alloc>
static __forceinline void copySet(tagBV *dst, tagBV *src)
{
    tagSBV *freeNode = dst->head;
    tagSBV *prev = freeNode;
    for (tagSBV *p = src->head; p; p = p->next) {
        if (!freeNode) {
            tagSBV *item = Alloc::node(dst);
            if (!prev) {
                item->next = dst->head;
                dst->head = item;
            } else {
                item->next = prev->next;
                prev->next = item;
            }
            prev = item;
        } else {
            prev = freeNode;
            freeNode = freeNode->next;
        }
        prev->firstBit = p->firstBit;
        prev->bits = p->bits;
    }
    while (freeNode) {
        tagSBV *next = freeNode->next;
        SbvFreeNode(dst, freeNode);
        freeNode = next;
    }
}

static __forceinline void mergeEdge(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        copySet<InlineAlloc>(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *left = *link;
    tagSBV *right = src->head;
    do {
        if (!right)
            return;
        unsigned long first = right->firstBit;
        if (left->firstBit >= first) {
            if (left->firstBit > first) {
                tagSBV *item = SbvAlloc(dst);
                item->firstBit = first;
                item->next = left;
                *link = item;
                left = item;
            }
            left->bits |= right->bits;
            right = right->next;
        }
        link = &left->next;
        left = *link;
    } while (left);
    for (; right; right = right->next) {
        tagSBV *item = SbvAlloc(dst);
        item->firstBit = right->firstBit;
        item->bits = right->bits;
        *link = item;
        link = &item->next;
    }
}

// Intersection with the live set. The next node is known before the current
// one can be freed; a word only the live set has just moves the live side on.
static __forceinline void retainLive(tagBV *dst, tagBV *live)
{
    tagSBV *left = dst->head;
    tagSBV *right = live->head;
    if (!right) {
        SbvFreeList(dst);
        return;
    }
    while (left) {
        if (!right) {
            SbvFreeRemaining(dst, left);
            break;
        }
        tagSBV *next;
        if (right->firstBit == left->firstBit) {
            left->bits &= right->bits;
            next = left->next;
            if (!left->bits)
                SbvFreeNode(dst, left);
            right = right->next;
        } else if (left->firstBit < right->firstBit) {
            next = left->next;
            SbvFreeNode(dst, left);
        } else {
            next = left;
            right = right->next;
        }
        left = next;
    }
}

static __forceinline int sameSet(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return false;
        right = right->next;
    }
    return right == 0;
}

static __forceinline void transfer(tagBV *dst, tagBV *input, tagBV *kill, tagBV *gen)
{
    SbvCopy(dst, input);
    SbvMinus(dst, kill);
    SbvOr(dst, gen);
}

// @ 0x1016a8c0 forced 0,1,2,3,4,5,6,78,7,8,9,10,18,19,20,21,46,47,48,49,50,51,52,22,23,24,37,38,39,40,41,42,43,44,25,26,27,28,29,30,62,63,64,12,11,13,14,15,16,17,32,53,34,35,36,65,66,54,55,56,57,58,59,60,61,69,31,33,68,67,75,70,71,72,73,74,76/77,79,45,80,81; speed off; prio t932 20; corder _p$1$4814 < _bv$1$4792 < _freeNode$1$4810; slot _link$1$4802 -4; counts entry=10356 fill @3=0 @4=10356 @1=10356 @2=63128 @23=0 @24=13366 @21=13366 @22=89387 @31=0 @32=102753 @29=102753 @30=36066; lines docs/forced/1016a8c0.txt
void GrgPropagateSetsBackwards(tagFUNC *func)
{
    for (tagBLOCK *b = func->fg->first; b; b = b->next) {
        tagBV *src = b->use;
        tagBV *dst = pooledSet(src->pool);
        copySet<CalledAlloc>(dst, src);
        b->liveIn = dst;
        b->liveOut = pooledSet(REGISTER_POOL);
    }

    tagBV *work = newSet();
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->fg->first->next; b; b = b->next) {
            releaseNodes(work);
            for (Edge *e = b->out; e; e = e->nextOut)
                mergeEdge(work, e->to->liveIn);
            if (!sameSet(work, b->liveOut)) {
                SbvCopy(b->liveOut, work);
                transfer(b->liveIn, work, b->kill, b->use);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(work);
}

// @ 0x1016afe0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,57,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,20,58,42,43,44,45,46,47,48,49,50,51,52,53,54,62,55,56,68,71,60,69,59,61,70,63,64,65,66,67/72,73,74; speed off; prio t870 20; prio t871 25; corder _p$1$4556 < _b$1$4537 < _bv$1$4544 < _freeNode$1$4554; slot _link$1$4547 -4; counts entry=5178 fill @1=5178 @2=31549 @17=7353 @18=51970 @27=0 @28=59323 @25=59323 @26=21223 @33=0 @34=59323 @45=40523 @46=18800; lines docs/forced/1016afe0.txt
void GrgPropagateSetsForwards(tagFUNC *func, int restrictToLive)
{
    for (tagBLOCK *b = func->fg->last; b; b = b->prev) {
        b->reachIn = newSet();
        b->reachOut = cloneSet(b->gen);
    }

    tagBV *work = newSet();
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->fg->last->prev; b; b = b->prev) {
            releaseNodes(work);
            for (Edge *e = b->in; e; e = e->nextIn)
                mergeEdge(work, e->from->reachOut);
            if (restrictToLive)
                retainLive(work, b->liveIn);
            if (!sameSet(work, b->reachIn)) {
                SbvCopy(b->reachIn, work);
                transfer(b->reachOut, work, b->kill, b->gen);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(work);
}
