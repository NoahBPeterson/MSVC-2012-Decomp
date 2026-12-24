// build: ltcg
// @ 0x101057b0 open 89% inline: the original inlines BvAllocPbv twice, SbvFreeList, SbvOr, sbvEqual, SbvCopy and SbvUnionMinus once each and calls the other sites; with those choices and guessed counts forced, block order and some blocks still differ
// Backward "may be used before set" propagation for the uninitialised-variable
// warning pass: one sparse bit vector per block, iterated to a fixed point.

struct tagBLOCK;
struct tagARC;
struct tagNATURALLOOP;

struct Tuple {
    void *field_0;
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    unsigned type;
    char field_14[4];
    Tuple *prev;                                   // 0x18
};

struct tagSBV {
    unsigned long firstBit;
    unsigned low, high;
    tagSBV *next;
};

struct tagBV {
    union {
        unsigned __int64 *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
    unsigned flags;
};

struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;                                // 0x18
    Tuple *marker;                                 // 0x1c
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
    char field_0[8];
    tagNATURALLOOP *next;                          // 0x08
    LoopBlock *blocks;                             // 0x0c
    char field_10[8];
    tagBV *field_18;                               // 0x18
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) VectorPools tls_450;

char *getmem(unsigned pool, unsigned size);

__forceinline tagSBV *SbvAlloc(tagBV *bv)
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
    node->low = 0;
    node->high = 0;
    return node;
}

__forceinline void SbvFreeNode(tagBV *bv, tagSBV *node)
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
    if (tls_450.first[pool])
        tls_450.last[pool]->next = node;
    else
        tls_450.first[pool] = node;
    tls_450.last[pool] = node;
}

static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline void ReturnVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = tls_450.vectors[pool];
    tls_450.vectors[pool] = bv;
}

__forceinline void SbvFree(tagBV *bv)
{
    if (bv) {
        ReturnList(bv);
        ReturnVector(bv);
    }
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

static __forceinline void releaseNode(tagBV *bv, tagSBV *node)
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
    if (tls_450.first[pool])
        tls_450.last[pool]->next = node;
    else
        tls_450.first[pool] = node;
    tls_450.last[pool] = node;
}

__forceinline void SbvCopy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = insertAfter(dst, prev, SbvAlloc(dst));
        }
        prev->firstBit = s->firstBit;
        prev->low = s->low;
        prev->high = s->high;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        releaseNode(dst, p);
        p = next;
    }
}

__forceinline void SbvOr(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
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
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->low |= s->low;
            p->high |= s->high;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (s) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->low = s->low;
        node->high = s->high;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

__forceinline void SbvMinus(tagBV *dst, tagBV *src)
{
    tagSBV *a = dst->head;
    tagSBV *b = src->head;
    while (a && b) {
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        if (left < right) {
            a = a->next;
        } else if (left > right) {
            b = b->next;
        } else {
            a->low &= ~b->low;
            a->high &= ~b->high;
            b = b->next;
            if (!a->low && !a->high) {
                tagSBV *node = a;
                a = a->next;
                releaseNode(dst, node);
            } else {
                a = a->next;
            }
        }
    }
}

static __forceinline tagBV *SbvCreateInl(int pool)
{
    tagBV *bv = tls_450.vectors[pool];
    if (bv) {
        tls_450.vectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
        bv->pool = pool;
    }
    return bv;
}

static __forceinline void SbvFreeListInl(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline int SbvCmpInl(tagBV *a, tagBV *b)
{
    tagSBV *left = a->head;
    tagSBV *right = b->head;
    while (right) {
        if (!left || right->firstBit != left->firstBit || right->low != left->low ||
            right->high != left->high)
            return 0;
        left = left->next;
        right = right->next;
    }
    return left == 0;
}

void __fastcall PropagateSetsBackwards(tagBLOCK *last)
{
    tagBLOCK *b;
    tagBV *tmp;
    tagBV *tmp2;
    int changed;
    for (b = last; b; b = b->prev) {
        tagBV *in = SbvCreateInl(b->use->pool);
        SbvCopy(b->use, in);
        b->in = in;
        b->out = SbvCreateInl(9);
    }
    tmp = SbvCreateInl(9);
    tmp2 = SbvCreateInl(9);
    do {
        changed = 0;
        for (b = last->prev; b; b = b->prev) {
            SbvFreeListInl(tmp);
            for (tagARC *a = b->outgoing; a; a = a->nextOut) {
                if (!(a->flags & 1))
                    continue;
                if (b->end && b->end->prev && b->end->prev->opcode == 0x54e)
                    continue;
                tagBLOCK *dst = a->destination;
                tagNATURALLOOP *loop = b->loop;
                if (loop && loop->blocks->block == b && dst->loop != loop) {
                    SbvCopy(tmp2, dst->in);
                    SbvMinus(tmp2, loop->field_18);
                    SbvOr(tmp, tmp2);
                    continue;
                }
                SbvOr(tmp, dst->in);
            }
            if (!SbvCmpInl(tmp, b->out)) {
                SbvCopy(b->out, tmp);
                SbvCopy(b->in, tmp);
                SbvMinus(b->def, b->in);
                SbvOr(b->use, b->in);
                changed = 1;
            }
        }
    } while (changed);
    for (b = last->prev; b; b = b->prev) {
        if (b->loop && b->loop->field_18) {
            SbvFree(b->loop->field_18);
            b->loop->field_18 = 0;
        }
    }
    SbvFree(tmp);
    SbvFree(tmp2);
}
