// build: ltcg /O2
// GdfCalcLiveDead (globdf.obj): the live and the dead symbols at the ends of the blocks of a region, by iteration until
// nothing changes. Both are backward problems: live is joined with "or" over the successors, dead with "and".
// The layouts are the field offsets read off c2.dll 17.00.61030; the sparse bit-vector steps that the original has in
// line are the library's (src/bitvect).

typedef unsigned __int64 BitWord;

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
struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];                     // 0x448
    tagSBV *last[47];                      // 0x504
    tagBV *vectors[47];                    // 0x5c0
    char field_67c[0xdd6c - 0x67c];
    tagBV *allDead;                        // 0xdd6c: the dead set that the end of a loop starts with
    char field_dd70[0x13000 - 0xdd70];
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

// The state through an accessor. Some of the steps below use it and some name tls_0 itself: that decides where c2 keeps
// the address for the next use and where it works it out again.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

struct tagFLOWEDGE {
    tagFLOWEDGE *nextSucc;                 // 0x00
    tagFLOWEDGE *nextPred;                 // 0x04
    struct tagBLOCK *pred;                 // 0x08
    struct tagBLOCK *succ;                 // 0x0c
};

struct LoopInfo {
    char field_0[0x4c];
    unsigned char flags;                   // 0x4c
};

struct tagBLOCK {
    unsigned field_0;                      // 0x00
    tagBLOCK *next;                        // 0x04
    tagFLOWEDGE *preds;                    // 0x08
    tagFLOWEDGE *succs;                    // 0x0c
    char field_10[8];
    unsigned flags;                        // 0x18
    char field_1c[8];
    tagBV *liveGen;                        // 0x24
    tagBV *liveKill;                       // 0x28
    tagBV *liveIn;                         // 0x2c: at the head of the block
    tagBV *liveOut;                        // 0x30: at its end
    tagBV *deadGen;                        // 0x34
    tagBV *deadKill;                       // 0x38
    tagBV *deadIn;                         // 0x3c
    tagBV *deadOut;                        // 0x40
    char field_44[0x68];
    LoopInfo *loop;                        // 0xac
    char field_b0[8];
    int number;                            // 0xb8: blocks are numbered in depth-first order
};

enum { BLOCK_FIXED = 0x200000 };           // tagBLOCK::flags: the sets at the block's end stay as they are

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };
char *__fastcall getmem(unsigned pool, unsigned size);

// ---- sparse bit vectors: the callees' bodies as in src/bitvect, which the link-time build of the original knew ----

__declspec(noinline) tagSBV *__fastcall SbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_0.state.first[pool];
    if (node) {
        tls_0.state.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.state.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.state.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// Each step that stands in line has a number for its place (Site), so that every copy is a function of its own and has
// its own share of the profile (docs/forced/100d59e0.txt). 0 is the copy in the called function.
template <int Site>
static __forceinline tagSBV *InsertAfter(tagBV *bv, tagSBV *prev, tagSBV *node)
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

__declspec(noinline) tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *prev)
{
    return InsertAfter<0>(bv, prev, SbvAlloc(bv));
}
template <int Site>
static __forceinline void SbvFreeNodeInl(tagBV *bv, tagSBV *freed)
{
    int pool = bv->pool;
    tagSBV *before = bv->head;
    while (before && before->next != freed)
        before = before->next;
    if (before)
        before->next = freed->next;
    else
        bv->head = freed->next;
    freed->next = 0;
    if (State()->first[pool])
        State()->last[pool]->next = freed;
    else
        State()->first[pool] = freed;
    State()->last[pool] = freed;
}

__declspec(noinline) void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node)
{
    SbvFreeNodeInl<0>(bv, node);
}

template <int Site>
static __forceinline void SbvFreeListInl(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (State()->first[pool])
            State()->last[pool]->next = bv->head;
        else
            tls_0.state.first[pool] = bv->head;
        for (tagSBV *item = bv->head; item; item = item->next) {
            if (!item->next) {
                tls_0.state.last[pool] = item;
                break;
            }
        }
        bv->head = 0;
    }
}

template <int Site>
static __forceinline void SbvFreeInl(tagBV *bv)
{
    if (bv) {
        SbvFreeListInl<Site>(bv);
        int pool = bv->pool;
        bv->nextFree = tls_0.state.vectors[pool];
        tls_0.state.vectors[pool] = bv;
    }
}

__declspec(noinline) void __fastcall SbvFree(tagBV *bv)
{
    SbvFreeInl<0>(bv);
}

template <int Site>
static __forceinline tagBV *BvAllocPbvInl(int pool)
{
    tagBV *bv = tls_0.state.vectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    State()->vectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}

__declspec(noinline) tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool)
{
    return BvAllocPbvInl<0>(pool);
}

// The original has these two steps in line at some sites and as calls at others.
template <int Site>
struct AddInline {
    static __forceinline tagSBV *add(tagBV *bv, tagSBV *prev) { return InsertAfter<Site>(bv, prev, SbvAlloc(bv)); }
};
struct AddCalled {
    static __forceinline tagSBV *add(tagBV *bv, tagSBV *prev) { return SbvAddNode(bv, prev); }
};
template <int Site>
struct FreeInline {
    static __forceinline void free(tagBV *bv, tagSBV *node) { SbvFreeNodeInl<Site>(bv, node); }
};
struct FreeCalled {
    static __forceinline void free(tagBV *bv, tagSBV *node) { SbvFreeNode(bv, node); }
};

template <int Site, class Add, class Free>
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
        tagSBV *rest = to->next;
        Free::free(dst, to);
        to = rest;
    }
}

__declspec(noinline) void __fastcall SbvCopy(tagBV *dst, tagBV *src)
{
    SbvCopyInl<0, AddCalled, FreeCalled>(dst, src);
}

template <int Site, class Free>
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
                Free::free(dst, emptied);
            } else {
                kept = kept->next;
            }
        }
    }
}

template <int Site>
static __forceinline void SbvOrInl(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopyInl<Site + 10, AddCalled, FreeCalled>(dst, src);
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
                made->firstBit = base;
                made->next = entry;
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

__declspec(noinline) void __fastcall SbvOr(tagBV *dst, tagBV *src)
{
    SbvOrInl<0>(dst, src);
}

__declspec(noinline) void __fastcall SbvAnd(tagBV *dst, tagBV *src)
{
    tagSBV *b = src->head;
    tagSBV *a = dst->head;
    if (!b) {
        SbvFreeListInl<1>(dst);
        return;
    }
    while (a) {
        tagSBV *next;
        if (!b || a->firstBit < b->firstBit) {
            next = a->next;
            SbvFreeNode(dst, a);
        } else if (a->firstBit > b->firstBit) {
            next = a;
            b = b->next;
        } else {
            a->bits &= b->bits;
            next = a->next;
            if (!a->bits)
                SbvFreeNode(dst, a);
            b = b->next;
        }
        a = next;
    }
}

template <int Site>
static __forceinline unsigned char SbvCmpInl(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return 0;
        right = right->next;
    }
    return right == 0;
}

__declspec(noinline) unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b)
{
    return SbvCmpInl<0>(a, b);
}

// out = (in - kill) | gen
template <int Site, class Copy, class Free>
static __forceinline void SbvUnionMinusInl(tagBV *out, tagBV *in, tagBV *kill, tagBV *gen)
{
    Copy::copy(out, in);
    SbvMinusInl<Site, Free>(out, kill);
    Copy::join(out, gen);
}

struct CopyCalled {
    static __forceinline void copy(tagBV *dst, tagBV *src) { SbvCopy(dst, src); }
    static __forceinline void join(tagBV *dst, tagBV *src) { SbvOr(dst, src); }
};
template <int Site, class Add, class Free>
struct CopyInline {
    static __forceinline void copy(tagBV *dst, tagBV *src) { SbvCopyInl<Site, Add, Free>(dst, src); }
    static __forceinline void join(tagBV *dst, tagBV *src) { SbvOrInl<Site>(dst, src); }
};

__declspec(noinline) void __fastcall SbvUnionMinus(tagBV *out, tagBV *in, tagBV *kill, tagBV *gen)
{
    SbvUnionMinusInl<0, CopyCalled, FreeCalled>(out, in, kill, gen);
}

// SbvCalcDataFlow (0x1018ddb0), in line at both of its sites: once an earlier block has changed, nobody needs a copy of
// the old set for a comparison. The link expanded less of the library at the first site than at the second.
static __forceinline void CalcLive(tagBV *out, tagBV *gen, tagBV *in, tagBV *kill, bool *changed)
{
    if (!*changed) {
        int pool = out->pool;
        tagBV *snapshot = BvAllocPbv((tagMEMPOOL)pool);
        snapshot->pool = pool;
        SbvCopy(snapshot, out);
        SbvUnionMinus(out, in, kill, gen);
        *changed = !SbvCmp(out, snapshot);
        SbvFree(snapshot);
    } else {
        SbvUnionMinusInl<1, CopyCalled, FreeInline<1> >(out, in, kill, gen);
    }
}

static __forceinline void CalcDead(tagBV *out, tagBV *gen, tagBV *in, tagBV *kill, bool *changed)
{
    if (!*changed) {
        int pool = out->pool;
        tagBV *old = BvAllocPbvInl<1>(pool);
        old->pool = pool;
        SbvCopyInl<4, AddInline<4>, FreeCalled>(old, out);
        SbvUnionMinusInl<2, CopyInline<2, AddCalled, FreeCalled>, FreeCalled>(out, in, kill, gen);
        *changed = !SbvCmpInl<1>(out, old);
        SbvFreeInl<2>(old);
    } else {
        SbvUnionMinusInl<3, CopyInline<3, AddInline<3>, FreeInline<3> >, FreeCalled>(out, in, kill, gen);
    }
}

// Loops first: a loop head whose back edge comes from a block with another way out starts with the set allDead.
// @ 0x100d59e0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,67,68,53,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,51,52,54,55,56,57,59,80,75,76,77,78,79~,81,82,118,84,85,86,87,88,89,144,145,147,148,149,150,151,152,130,110,111,60,61,62,63,64,65,66,112,113,114,115,116,117,69,70,71,72,73,74,122,135,123,131,132,133,134,124,125,126,127,128,129,90,91,92,93,94,95,96,97,98,99,119,120,121,153,154,155,156,157,158,159,160,161,83,136,137,138,139,140,100,165,166,167,168,102,103,104,105,106,107,108,109,172,58,143,146,163,164,162,101,142,50,171,141/174,175,176,177,178,179,173,170,169~; lines docs/forced/100d59e0.txt
void __fastcall GdfCalcLiveDead(tagBLOCK *region, tagBLOCK *first)
{
    tagBLOCK *end = region->next;
    for (tagBLOCK *block = first; block != end; block = block->next) {
        if (!block->loop || (block->loop->flags & 1))
            continue;
        for (tagFLOWEDGE *edge = block->preds; edge; edge = edge->nextPred) {
            if (block->number <= edge->pred->number && edge->pred->succs->nextSucc) {
                SbvCopy(block->deadIn, State()->allDead);
                break;
            }
        }
    }

    bool changed;
    do {
        changed = false;
        tagBLOCK *last = region->next;
        for (tagBLOCK *b = first; b != last; b = b->next) {
            tagFLOWEDGE *out = b->succs;
            if (out && !(b->flags & BLOCK_FIXED)) {
                tagBLOCK *succ = out->succ;
                SbvCopy(b->liveOut, succ->liveIn);
                SbvCopy(b->deadOut, succ->deadIn);
                for (out = out->nextSucc; out; out = out->nextSucc) {
                    succ = out->succ;
                    SbvOr(b->liveOut, succ->liveIn);
                    SbvAnd(b->deadOut, succ->deadIn);
                }
            }
            CalcLive(b->liveIn, b->liveGen, b->liveOut, b->liveKill, &changed);
            CalcDead(b->deadIn, b->deadGen, b->deadOut, b->deadKill, &changed);
        }
    } while (changed);
}
