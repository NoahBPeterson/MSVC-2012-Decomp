// Global data-flow: update the dead and kill sets of the symbols that are
// aliased by the symbols of the alias bit vector.
//
// The bit-vector library (bitvect.obj) is inlined all through the original,
// so its small routines stand here as __forceinline local copies.  Offsets in
// the TLS block are the ones 17.00.61030 reads.

#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;

struct tagSBV;
struct tagBV;
struct tagSBVNEXTPOS;

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };

// A sparse bit vector: a sorted chain of 64-bit words, one per 64-bit chunk.
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;                  // +0x0  first bit of the chunk
    BitWord bits;                       // +0x4
    tagSBV *next;                       // +0xc
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;                   // +0x0
        tagBV *nextFree;                // +0x0  when it is on the free list
    };
    signed char pool;                   // +0x4
};

// The cursor SbvNextEx advances.
struct tagSBVNEXTPOS {
    tagSBV *node;                       // +0x0
    BitWord remaining;                  // +0x4
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct tagSYMBOL {
    char pad_0[0x28];
    unsigned hash;                      // +0x28
};

struct FESymMapEntry {
    FESymMapEntry *next;                // +0x0
    tagSYMBOL *sym;                     // +0x4
    void *beSym;                        // +0x8
    unsigned pasIndex;                  // +0xc
};

// One 0x64-byte slot of the PAS table; the code points 0xc into it.
struct PasEntry {
    char pad_0[4];
    tagSYMBOL *symbol;                  // +0x4
    char pad_8[8];
    PasEntry *next;                     // +0x10
    char pad_14[0xc];
    unsigned number;                    // +0x20  bit position in the PAS sets
};

struct PasTable {
    char pad_0[4];
    void **blocks;                      // +4
};

extern __declspec(thread) unsigned char tls_0[0x13000];
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline VectorPools *Pools()
{
    return (VectorPools *)(tls_0 + 0x450);
}

// SbvFreeList: give the node chain back to its pool's free list.
static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        VectorPools *pools = Pools();
        int pool = bv->pool;
        if (pools->first[pool])
            pools->last[pool]->next = bv->head;
        else
            pools->first[pool] = bv->head;
        tagSBV *node = bv->head;
        while (node->next)
            node = node->next;
        pools->last[pool] = node;
        bv->head = 0;
    }
}

// SbvAlloc: a node from the pool, refilling it ten at a time.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    VectorPools *pools = Pools();
    int pool = bv->pool;
    tagSBV *node = pools->first[pool];
    if (node) {
        pools->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        pools->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        pools->last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvGetOrAddNode: the node of `bit`'s chunk, made when the vector has none.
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

// SbvSetBit, inlined.
static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// The bit scan of SbvNextEx: the lowest set bit of a two-word chunk.
union ScanWord {
    BitWord bits;
    struct { unsigned long low, high; } halves;
};

// The continuation of SbvNextEx, inlined: the next bit of the cursor.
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
    ScanWord bits, keep;
    bits.bits = pos->remaining;
    unsigned long high = bits.halves.high;
    unsigned long low = bits.halves.low;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = high;
        base = 32;
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + (offset + base);
    keep.bits = BIT_clear_masks[index & 63];
    bits.halves.low = keep.halves.low & low;
    bits.halves.high = keep.halves.high & high;
    pos->remaining = bits.bits;
    return index;
}

// SbvNextEx, inlined: start the cursor on `bv` (when given) and take a bit.
static __forceinline unsigned long NextBitFrom(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        pos->remaining = pos->node ? pos->node->bits : 0;
    }
    return NextBit(pos);
}

// SbvOr, inlined: dst |= src.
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
        if (d->firstBit < s->firstBit) {
            link = &d->next;
            d = *link;
            continue;
        }
        if (d->firstBit == s->firstBit) {
            d->bits |= s->bits;
            s = s->next;
        } else {
            tagSBV *node = SbvAlloc(dst);
            node->firstBit = s->firstBit;
            node->next = d;
            *link = node;
            node->bits |= s->bits;
            s = s->next;
            d = node;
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

// SbvMinus, inlined: dst &= ~src.
static __forceinline void MinusInline(tagBV *dst, tagBV *src)
{
    tagSBV *d = dst->head;
    tagSBV *s = src->head;
    while (d && s) {
        if (s->firstBit < d->firstBit) {
            s = s->next;
            continue;
        }
        if (s->firstBit > d->firstBit) {
            d = d->next;
            continue;
        }
        d->bits &= ~s->bits;
        tagSBV *empty = d->bits ? 0 : d;
        d = d->next;
        s = s->next;
        if (empty) {
            // give the emptied node back to its pool
            tagSBV **link = &dst->head;
            while (*link != empty)
                link = &(*link)->next;
            *link = empty->next;
            VectorPools *pools = Pools();
            int pool = dst->pool;
            empty->next = pools->first[pool];
            pools->first[pool] = empty;
        }
    }
}

// SSGetPASIndex, inlined: the PAS index of a front-end symbol, 0 when it has none.
static __forceinline unsigned PasIndexOf(tagSYMBOL *symbol)
{
    FESymMapEntry *entry = (*(FESymMapEntry ***)(tls_0 + 0x858))[symbol->hash & 0x3ff];
    while (entry && entry->sym != symbol)
        entry = entry->next;
    return entry ? entry->pasIndex : 0;
}

// @ 0x1014c640 open 86% regalloc: the two cursors and the pool bookkeeping spill differently from the original; the inlined bit-vector walks are reconstructed
#pragma optimize("t", on)
void __fastcall GdfUpdateDeadKillForAliasedSyms()
{
    tagBV *set = BvAllocPbv(MEMPOOL_GLOBAL);
    set->pool = MEMPOOL_GLOBAL;
    tagSBVNEXTPOS pos;
    unsigned bit = SbvNextEx(*(tagBV **)(tls_0 + 0xec14), &pos);
    while (bit != ~0u) {
        PasTable *table = *(PasTable **)(tls_0 + 0x11534);
        PasEntry *entry = (PasEntry *)((char *)table->blocks[bit >> 5] + (bit & 0x1f) * 0x64 + 0xc);
        ReturnList(set);
        for (PasEntry *e = entry; e; e = e->next)
            SetBit(set, e->number);
        tagBV *aliases = (*(tagBV ***)(tls_0 + 0xebc8))[PasIndexOf(entry->symbol)];
        if (aliases) {
            tagSBVNEXTPOS inner;
            for (unsigned a = NextBitFrom(aliases, &inner); a != ~0u; a = NextBit(&inner)) {
                tagBV *other = (*(tagBV ***)(tls_0 + 0xe2a0))[a];
                if (other)
                    OrInline(other, set);
            }
        }
        bit = NextBit(&pos);
    }
    SbvFreeList(set);
    VectorPools *pools = Pools();
    int pool = set->pool;
    set->nextFree = pools->vectors[pool];
    pools->vectors[pool] = set;
}
#pragma optimize("", on)

// ---------------------------------------------------------------------------
// GdfCalcLiveDead
// ---------------------------------------------------------------------------

struct tagFLOWEDGE {
    tagFLOWEDGE *next;                  // +0x0
    char pad_4[8];
    struct tagBLOCK *block;             // +0xc
};

struct tagBLOCK {
    unsigned field_0;                   // +0x0
    tagBLOCK *field_4;                  // +0x4  the block after this one in the region
    void *field_8;                      // +0x8  list of region entries
    tagFLOWEDGE *field_c;               // +0xc  successors
    char pad_10[8];
    unsigned field_18;                  // +0x18 flags
    char pad_1c[4];
    void *first;                        // +0x20
    tagBV *bv_24;                       // +0x24
    tagBV *bv_28;                       // +0x28
    tagBV *bv_2c;                       // +0x2c
    tagBV *bv_30;                       // +0x30
    tagBV *bv_34;                       // +0x34
    tagBV *bv_38;                       // +0x38
    tagBV *bv_3c;                       // +0x3c
    tagBV *bv_40;                       // +0x40
    char pad_44[0x68];
    void *field_ac;                     // +0xac
    char pad_b0[8];
    unsigned field_b8;                  // +0xb8
};

struct RegionEntry {
    char pad_0[4];
    RegionEntry *next;                  // +0x4
    tagBLOCK *block;                    // +0x8
};

void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvUnionMinus(tagBV *dst, tagBV *src, tagBV *remove, tagBV *add);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *prev);

struct LiveBlockInfo {
    char pad_0[0x4c];
    unsigned char flags;
};

struct LiveState {
    char pad_0[0xdd74];
    tagBV *mask;
};

// When the pass has already changed a set there is no need for another
// snapshot. In the expanded transfer functions, emptied words go to the
// tail of the free list so that successive allocations preserve FIFO order.
static __forceinline void ReleaseLiveWord(tagBV *v, tagSBV *word)
{
    tagSBV *prev = v->head;
    while (prev && prev->next != word)
        prev = prev->next;
    if (prev)
        prev->next = word->next;
    else
        v->head = word->next;
    VectorPools *pools = Pools();
    int pool = v->pool;
    word->next = 0;
    if (pools->first[pool])
        pools->last[pool]->next = word;
    else
        pools->first[pool] = word;
    pools->last[pool] = word;
}

// The expanded copies differ by call site. Some call SbvAddNode or
// SbvFreeNode directly while others include the corresponding list walk.
template<bool inlineAdd, bool inlineFree>
static __forceinline void CopyLiveWords(tagBV *dst, tagBV *src)
{
    tagSBV *prev = 0;
    tagSBV *out = dst->head;
    for (tagSBV *in = src->head; in; in = in->next) {
        if (out) {
            prev = out;
            out = out->next;
        } else if (inlineAdd) {
            tagSBV *fresh = SbvAlloc(dst);
            if (prev) {
                fresh->next = prev->next;
                prev->next = fresh;
            } else {
                fresh->next = dst->head;
                dst->head = fresh;
            }
            prev = fresh;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = in->firstBit;
        prev->bits = in->bits;
    }
    while (out) {
        tagSBV *extra = out;
        out = out->next;
        if (inlineFree)
            ReleaseLiveWord(dst, extra);
        else
            SbvFreeNode(dst, extra);
    }
}

template<bool inlineFree>
static __forceinline void SubtractLiveWords(tagBV *dst, tagBV *src)
{
    tagSBV *out = dst->head;
    tagSBV *in = src->head;
    while (out && in) {
        if (out->firstBit > in->firstBit) {
            in = in->next;
            continue;
        }
        if (out->firstBit == in->firstBit) {
            out->bits &= ~in->bits;
            in = in->next;
            if (!out->bits) {
                tagSBV *empty = out;
                out = out->next;
                if (inlineFree)
                    ReleaseLiveWord(dst, empty);
                else
                    SbvFreeNode(dst, empty);
                continue;
            }
        }
        out = out->next;
    }
}

template<bool changed>
static __forceinline void TransferDead(tagBV *dst, tagBV *src, tagBV *remove, tagBV *add)
{
    CopyLiveWords<changed, changed>(dst, src);
    SubtractLiveWords<false>(dst, remove);
    if (dst->head)
        OrInline(dst, add);
    else
        CopyLiveWords<false, false>(dst, add);
}

static __forceinline bool DifferentLiveWords(tagBV *a, tagBV *b)
{
    tagSBV *p = a->head, *q = b->head;
    while (p) {
        if (!q || p->firstBit != q->firstBit || p->bits != q->bits)
            return true;
        p = p->next;
        q = q->next;
    }
    return q != 0;
}

// @ 0x100d59e0 open 80% frame: copy and union cursors use a 0x30 frame instead of 0x3c and the free-list paths are laid out differently
void __fastcall GdfCalcLiveDead(tagBLOCK *region, tagBLOCK *block)
{
    tagBLOCK *end = region->field_4;
    for (tagBLOCK *b = block; b != end; b = b->field_4) {
        LiveBlockInfo *info = (LiveBlockInfo *)b->field_ac;
        if (!info || (info->flags & 1))
            continue;
        for (RegionEntry *e = (RegionEntry *)b->field_8; e; e = e->next) {
            if ((int)b->field_b8 <= (int)e->block->field_b8 && e->block->field_c->next) {
                SbvCopy(b->bv_3c, ((LiveState *)tls_0)->mask);
                break;
            }
        }
    }

    bool changed;
    do {
        changed = false;
        end = region->field_4;
        for (tagBLOCK *b = block; b != end; b = b->field_4) {
            tagFLOWEDGE *edge = b->field_c;
            if (edge && !(b->field_18 & 0x200000)) {
                tagBLOCK *succ = edge->block;
                SbvCopy(b->bv_30, succ->bv_2c);
                SbvCopy(b->bv_40, succ->bv_3c);
                for (edge = edge->next; edge; edge = edge->next) {
                    succ = edge->block;
                    SbvOr(b->bv_30, succ->bv_2c);
                    SbvAnd(b->bv_40, succ->bv_3c);
                }
            }

            tagBV *dst = b->bv_2c, *src = b->bv_30;
            tagBV *remove = b->bv_28, *add = b->bv_24;
            if (changed) {
                SbvCopy(dst, src);
                SubtractLiveWords<true>(dst, remove);
                SbvOr(dst, add);
            } else {
                int pool = dst->pool;
                tagBV *old = BvAllocPbv((tagMEMPOOL)pool);
                old->pool = (signed char)pool;
                SbvCopy(old, dst);
                SbvUnionMinus(dst, src, remove, add);
                changed = !SbvCmp(dst, old);
                SbvFree(old);
            }

            dst = b->bv_3c;
            src = b->bv_40;
            remove = b->bv_38;
            add = b->bv_34;
            if (changed) {
                TransferDead<true>(dst, src, remove, add);
            } else {
                int pool = dst->pool;
                VectorPools *pools = Pools();
                tagBV *old = pools->vectors[pool];
                if (old)
                    pools->vectors[pool] = old->nextFree;
                else
                    old = (tagBV *)getmem(pool, sizeof(tagBV));
                old->head = 0;
                old->pool = (signed char)pool;
                CopyLiveWords<true, false>(old, dst);
                TransferDead<false>(dst, src, remove, add);
                changed = DifferentLiveWords(dst, old);
                ReturnList(old);
                old->nextFree = pools->vectors[old->pool];
                pools->vectors[old->pool] = old;
            }
        }
    } while (changed);
}

// ---------------------------------------------------------------------------
// GdfUpdateGenKillForAvail
// ---------------------------------------------------------------------------

struct SymInfo {
    char pad_0[0xc];
    SymInfo *children;                 // +0xc  alias entries, chained at +0x10
    char pad_10[0xc];
    void *field_1c;                    // +0x1c
    unsigned number;                   // +0x20
    char pad_24[0x16];
    unsigned short flags_3a;           // +0x3a
    char pad_3c[0x10];
    unsigned field_4c;                 // +0x4c
    unsigned field_50;                 // +0x50
};

struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;                 // +0x4
    char pad_8[4];
    unsigned char kind;                // +0xc
    char pad_d[3];
    tagSYM *next;                      // +0x10
    char pad_14[0x10];
    SymInfo *tag;                      // +0x24
};

struct AliasEntry {
    char pad_0[0x10];
    AliasEntry *next;                  // +0x10
    char pad_14[0xc];
    unsigned number;                   // +0x20
};

class Tuple {
public:
    char pad_0[8];
    unsigned opcode;                   // +0x8
    char pad_c[0x19];
    unsigned char field_25;            // +0x25
    char pad_26[0xa];
    void *field_30;                    // +0x30
    tagSYM *field_34;                  // +0x34
};

int __fastcall GoptIsCompromisedExpression(Tuple *t);

// The three set updates of a killed alias set (GdfKillAliasesSym inlined).
static __forceinline void KillAliasesOf(tagBV *bv)
{
    SbvOr(*(tagBV **)(tls_0 + 0xdd6c), bv);
    SbvOr(*(tagBV **)(tls_0 + 0xdd68), bv);
    SbvMinus(*(tagBV **)(tls_0 + 0xdd64), bv);
}

// The bit enters the generated set and leaves the killed one.
static __forceinline void GenKillBit(tagBV *gen, tagBV *kill, unsigned bit)
{
    tagSBV *g = GetOrAddNode(gen, bit);
    g->bits |= BIT_masks[bit & 0x3f];
    tagSBV *k = kill->head;
    while (k && k->firstBit < (bit & ~63u))
        k = k->next;
    if (!k || k->firstBit != (bit & ~63u))
        return;
    k->bits &= BIT_clear_masks[bit & 0x3f];
    if (!k->bits)
        SbvFreeNode(kill, k);
}

// @ 0x10058150 open 20% partial: entry tests, the gen/kill bit update and the alias-set updates only
#pragma optimize("t", on)
void __fastcall GdfUpdateGenKillForAvail(Tuple *t)
{
    if (t->field_25 == 0x12)
        return;
    unsigned char *tls = tls_0;
    ++*(unsigned *)(tls + 0xde4c);
    tagBV *gen = *(tagBV **)(tls + 0xdd64);
    tagBV *kill = *(tagBV **)(tls + 0xdd68);

    if (t->opcode != 0x510) {
        for (tagSYM *s = t->field_34; s; s = s->next) {
            if (s->kind != 2)
                continue;
            if (t->field_25 == 1)
                continue;
            SymInfo *tag = s->tag;
            if (!tag->field_1c || (tag->flags_3a & 1) || t->field_25 == 0xe)
                continue;
            if (GoptIsCompromisedExpression(t))
                continue;
            if (tag->field_4c) {
                KillAliasesOf((*(tagBV ***)(tls + 0xe298))[tag->number]);
            } else {
                for (AliasEntry *u = (AliasEntry *)tag->children; u; u = u->next) {
                    if (u != (AliasEntry *)tag)
                        GenKillBit(gen, kill, u->number);
                }
            }
        }
    }

    tagSYM *s = t->field_34;
    if (s && ((1u << s->kind) & 6) && s->tag->field_1c && !(s->tag->flags_3a & 1))
        GenKillBit(gen, kill, s->tag->number);

    if (t->opcode == 0x510) {
        // expression tuple: its operands' alias sets are merged into gen/kill
        for (tagSYM *d = t->field_34; d; d = d->next)
            KillAliasesOf((*(tagBV ***)(tls + 0xe298))[d->tag->number]);
    }
}
