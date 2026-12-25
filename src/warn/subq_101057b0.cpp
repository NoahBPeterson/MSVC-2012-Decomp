// build: /O2 /Oy-
// Backward "may be used before set" propagation for the uninitialised-variable
// warning pass: one sparse bit vector per block, iterated to a fixed point.

// Sparse vector as in bitvect/storage.h.
typedef unsigned __int64 BitWord;
enum tagMEMPOOL : int;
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

struct tagBLOCK;
struct tagNATURALLOOP;

struct Tuple {
    void *field_0;
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    char field_c[0xc];
    Tuple *prev;                                   // 0x18
};

// The original compares the field in memory with 0 and then loads it for the use. The assertion gives that; without it
// c2 loads the field once and tests the register.
static __forceinline Tuple *PrevOf(Tuple *t)
{
    Tuple *prev = t->prev;
    __assume(t != 0);
    return prev;
}

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
    unsigned char flags;                           // 0x10
};

struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0x10];
    Tuple *end;                                    // 0x20
    char field_24[8];
    tagBV *def;                                    // 0x2c
    tagBV *use;                                    // 0x30
    char field_34[0x14];
    tagBV *in;                                     // 0x48
    tagBV *out;                                    // 0x4c
    char field_50[0x60];
    tagNATURALLOOP *loop;                          // 0xb0
};

struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};

struct tagNATURALLOOP {
    char field_0[0xc];
    LoopBlock *blocks;                             // 0x0c
    char field_10[8];
    tagBV *defined;                                // 0x18
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *bv);
void SbvFreeNode(tagBV *bv, tagSBV *node);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvOr(tagBV *dst, tagBV *src);
void SbvMinus(tagBV *dst, tagBV *src);
void SbvFree(tagBV *bv);

// The thread's state from offset 8 on, with the same free lists.
struct ThreadState {
    char field_8[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) ThreadState tls_8;

// The assertion keeps this address as a value of its own, and each use adds the index of its pool. Without it c2 folds
// address and index into one value (and the frame is a slot smaller).
static __forceinline ThreadState *getState()
{
    ThreadState *s = &tls_8;
    __assume(s != 0);
    return s;
}

// The original has some calls of the bit-vector functions in line and leaves others as calls. The bodies in line are
// those of src/bitvect: BvAllocPbv (take.cpp), SbvAlloc, SbvCopy and SbvOr (bulk.cpp), SbvFreeList (storage.cpp),
// SbvCmp (sets.cpp) and SbvUnionMinus (unionminus.cpp).
static __forceinline tagBV *TakeVector(int pool)
{
    tagBV *bv = getState()->vectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    getState()->vectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}

static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = getState()->first[pool];
    if (node) {
        getState()->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        getState()->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        getState()->last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *insertAfter(tagBV *bv, tagSBV *prev, tagSBV *node)
{
    if (!prev) {
        node->next = bv->head;
        bv->head = node;
    } else {
        node->next = prev->next;
        prev->next = node;
    }
    return node;
}

// SbvCopy with SbvAlloc left as a call.
static __forceinline void CopyBits(tagBV *dst, tagBV *src)
{
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    tagSBV *s = src->head;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = insertAfter(dst, prev, SbvAlloc(dst));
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

// SbvCopy with SbvAlloc in line too.
static __forceinline void CopyBitsAllInline(tagBV *dst, tagBV *src)
{
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    tagSBV *s = src->head;
    while (s) {
        tagSBV *node;
        if (p) {
            node = p;
            p = p->next;
        } else {
            node = allocateNode(dst);
            insertAfter(dst, prev, node);
        }
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        prev = node;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

// SbvOr. Both cases of the merge loop step on for themselves, as there: c2 merges the two tails, but only the doubled
// step gives `p` and `link` the use counts that put the stack slots closest to the original's. The same in UnionMinus,
// though SbvUnionMinus itself is matched with a single step.
static __forceinline void AddBits(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        CopyBitsAllInline(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        unsigned long current = p->firstBit;
        if (current >= base) {
            if (current > base) {
                tagSBV *node = SbvAlloc(dst);
                node->firstBit = base;
                node->next = p;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
            link = &p->next;
            p = *link;
        } else {
            link = &p->next;
            p = *link;
        }
    } while (p);
    while (s) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

static __forceinline void FreeBits(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        tagSBV *first = getState()->first[pool];
        if (first)
            getState()->last[pool]->next = bv->head;
        else
            getState()->first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                getState()->last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline unsigned char SameBits(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return 0;
        right = right->next;
    }
    if (right)
        return 0;
    return 1;
}

// dst = (in - kill) | gen
static __forceinline void UnionMinus(tagBV *dst, tagBV *in, tagBV *kill, tagBV *gen)
{
    CopyBits(dst, in);
    tagSBV *p = dst->head;
    tagSBV *k = kill->head;
    while (p && k) {
        unsigned long right = k->firstBit;
        unsigned long left = p->firstBit;
        if (left < right) {
            p = p->next;
        } else if (left > right) {
            k = k->next;
        } else {
            p->bits &= ~k->bits;
            k = k->next;
            if (!p->bits) {
                tagSBV *old = p;
                p = p->next;
                SbvFreeNode(dst, old);
            } else {
                p = p->next;
            }
        }
    }
    if (!dst->head) {
        SbvCopy(dst, gen);
        return;
    }
    tagSBV **link = &dst->head;
    p = *link;
    tagSBV *s = gen->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = SbvAlloc(dst);
                node->firstBit = base;
                node->next = p;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
            link = &p->next;
            p = *link;
        } else {
            link = &p->next;
            p = *link;
        }
    } while (p);
    for (; s; s = s->next) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        link = &node->next;
    }
}

// @ 0x101057b0 forced 0,1,2,3,4,93,5,6,7,8,9,10,11,12,13,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,14,42,15,16,17,18,110,113,114,19,88,89,90,91,92~,20,21,22,23,41~,43,127,45,46,47,48,136,137,138,24,25,26,27,28,29,30,31,32,33,34,70,71,72,73,74,75,76,35,36,100,101,133,102,37,38,39,40,139,140,141,142,144,145,146,147,148,149,80,94,130,134,150,131,132~,111,112,118,119,120,121,122,123,124,125,49,44,104,105,106,107,108,50,51,86,151,128,87,129,103,117,81,82,83,84,85,126,97,98,99,152,135,143,69/109,116,115~,77,78,79,96,95~; lines docs/forced/101057b0.txt
void PropagateSetsBackwards(tagBLOCK *last)
{
    tagBLOCK *b;
    for (b = last; b; b = b->prev) {
        tagBV *use = b->use;
        int pool = use->pool;
        tagBV *in = TakeVector(pool);
        in->pool = pool;
        CopyBits(in, use);
        b->in = in;
        tagBV *out = TakeVector(9);
        out->pool = 9;
        b->out = out;
    }
    tagBV *set = BvAllocPbv((tagMEMPOOL)9);
    set->pool = 9;
    tagBV *outside = BvAllocPbv((tagMEMPOOL)9);
    outside->pool = 9;
    int changed;
    do {
        changed = 0;
        for (b = last->prev; b; b = b->prev) {
            FreeBits(set);
            for (tagARC *a = b->outgoing; a; a = a->nextOut) {
                if (!(a->flags & 1))
                    continue;
                if (b->end && PrevOf(b->end) && PrevOf(b->end)->opcode == 0x54e)
                    continue;
                tagNATURALLOOP *loop = b->loop;
                if (loop && b == loop->blocks->block && a->destination->loop != loop) {
                    tagBV *defined = loop->defined;
                    SbvCopy(outside, a->destination->in);
                    SbvMinus(outside, defined);
                    SbvOr(set, outside);
                } else {
                    AddBits(set, a->destination->in);
                }
            }
            if (!SameBits(set, b->out)) {
                CopyBitsAllInline(b->out, set);
                UnionMinus(b->in, set, b->def, b->use);
                changed = 1;
            }
        }
    } while (changed);
    for (b = last->prev; b; b = b->prev) {
        tagNATURALLOOP *loop = b->loop;
        if (loop && loop->defined) {
            SbvFree(loop->defined);
            loop->defined = 0;
        }
    }
    SbvFree(set);
    SbvFree(outside);
}
