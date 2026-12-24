// build: /O2 /Oy-
#include "tuple.h"

// Stack slot coloring. The local pass records first references on operands.
// The reverse pass consumes the same marks and returns the block vectors.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL { StackPool = 9 };

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;
        tagBV *nextFree;
    };
    signed char pool;
};
struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct ThreadState {
    char field_0[0x448];
    VectorPools pools;
};
extern __declspec(thread) ThreadState tls_8;

// As in BvAllocPbv the pools are addressed relative to the thread state.
static __forceinline ThreadState *getState()
{
    ThreadState *s = &tls_8;
    __assume(s != 0);
    return s;
}

extern __declspec(thread) tagBV *tls_ec18;

// Read again at each use, like the other fields of the thread state.
static __forceinline tagBV *excludedSymbols()
{
    tagBV **set = &tls_ec18;
    __assume(set != 0);
    return *set;
}
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
tagPAS *ItfGetPas(unsigned);
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *equiv;
    char field_10[16];
    unsigned long number;
    char field_24[20];
    tagPAS *members;
    int field_3c;
    int slot;
};

enum { FirstRef = 0x20000 };
static __forceinline unsigned pasIndex(Tuple *op)
{
    return op->kind == 6 ? op->field_28 : op->field_24;
}

// During these two passes indirect operands use their link field for the
// subset of slots marked by FirstRef.
static __forceinline tagBV *firstSlots(Tuple *op)
{
    return (tagBV *)op->ud_link;
}

struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    Arc *incoming, *outgoing;
    char field_10[12];
    Tuple *begin, *end;
    tagBV *uses, *defs, *kills;
    tagBV *liveIn, *liveOut, *reachIn, *reachOut;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; };

class StackPack {
    char field_0[12];
    tagBV **liveOnDef;
    char field_10[8];
    tagBV *allocated;
protected:
    void ComputeLocalLiveness(tagFUNC *);
    void ComputeLiveOnDef(tagFUNC *);
};

static __forceinline tagBV *newSet()
{
    tagBV *set = BvAllocPbv(StackPool);
    set->pool = StackPool;
    return set;
}

static __forceinline bool contains(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->firstBit >= first)
            return p->firstBit == first && (p->bits & BIT_masks[bit & 63]) != 0;
    }
    return false;
}

static __forceinline tagSBV *findOrInsert(tagBV *set, unsigned long first)
{
    // The place in the list is in a stack slot in the original, read once after the allocation;
    // volatile stands in for that.
    tagSBV **volatile link = &set->head;
    tagSBV *p = set->head;
    while (p) {
        if (p->firstBit >= first) {
            if (p->firstBit == first)
                return p;
            break;
        }
        link = &p->next;
        p = *link;
    }
    p = SbvAlloc(set);
    p->firstBit = first;
    tagSBV **at = link;
    p->next = *at;
    *at = p;
    return p;
}

static __forceinline void addSlot(tagBV *set, unsigned long slot)
{
    BitWord mask;       // declared before the node: the registers follow the order
    tagSBV *node = findOrInsert(set, slot & ~63UL);
    mask = BIT_masks[slot & 63];
    node->bits |= mask;
}

// A points-at set can include one level of grouped symbols. Resume the
// outer list when the last member of a group has been visited.
struct Slots {
    tagPAS *p, *group;

    __forceinline Slots(unsigned index) : p(ItfGetPas(index)), group(0) {}

    __forceinline bool current(int &slot) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            group = p;
            p = sym->members;
            if (!p) {
                // The empty-group branch skips directly to the next entry,
                // retaining the saved group until advance reaches list end.
                p = group->next;
                return false;
            }
            sym = p->sym;
        }
        slot = sym->slot;
        return true;
    }

    __forceinline void advance() {
        tagPAS *outer = group;
        p = p->next;
        if (!p && outer) {
            group = 0;
            p = outer->next;
        }
    }
};

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = getState()->pools.first[pool];
    if (node) {
        getState()->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        getState()->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        getState()->pools.last[pool] = end;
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

// Only the forward pass inlines allocation when copying into an empty set.
template<bool Forward>
static __forceinline void copyWords(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = insertAfter(dst, prev, Forward ? allocateNode(dst) : SbvAlloc(dst));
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

template<bool Forward>
static __forceinline void merge(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        copyWords<Forward>(dst, src);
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
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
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

static __forceinline void recycleWords(tagBV *set)
{
    if (set->head) {
        int pool = set->pool;
        if (getState()->pools.first[pool])
            getState()->pools.last[pool]->next = set->head;
        else
            getState()->pools.first[pool] = set->head;
        for (tagSBV *p = set->head; p; p = p->next) {
            if (!p->next) {
                getState()->pools.last[pool] = p;
                break;
            }
        }
        set->head = 0;
    }
}

template<bool Def>
static __forceinline void scanIndirect(tagBLOCK *b, Tuple *op)
{
    unsigned index = pasIndex(op);
    op->operandFlags &= ~FirstRef;
    Slots it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0 && !contains(Def ? b->defs : b->kills, slot)) {
            addSlot(Def ? b->defs : b->uses, slot);
            if (Def || !contains(b->defs, slot)) {
                if (!(op->operandFlags & FirstRef)) {
                    op->operandFlags |= FirstRef;
                    op->ud_link = (Tuple *)newSet();
                }
                addSlot(firstSlots(op), slot);
            }
        }
        it.advance();
    }
}

// @ 0x100d4540 open 93% regalloc: whole body; addSlot's link is in a slot as in the original. Left: 32 local bytes versus 40 (the original also keeps the word's first bit and the slot number in memory there, and merge's link in its first loop; a volatile one there loses instructions), the zero kept in a register, and the block order, which follows the profile
void StackPack::ComputeLocalLiveness(tagFUNC *func)
{
    // Both passes skip kinds below 2 before dispatching the remaining kinds.
    tagBV *temp = newSet();
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        b->liveIn = newSet();
        b->liveOut = newSet();
        b->reachIn = newSet();
        b->reachOut = newSet();
        b->uses = newSet();
        b->defs = newSet();
        b->kills = newSet();
        if (b == func->graph->first) {
            SbvCopy(b->liveIn, allocated);
            SbvCopy(b->defs, allocated);
        }
        for (Tuple *t = b->begin; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *op = t->src; op; op = op->next) {
                int kind = op->kind;
                if (kind < 2)
                    continue;
                switch (kind) {
                case 2: {
                    int slot = op->sym->equiv->slot;
                    if (slot >= 0 && !SbvTestBit(b->kills, slot)) {
                        SbvSetBit(b->uses, slot);
                        if (!SbvTestBit(b->defs, slot))
                            op->operandFlags |= FirstRef;
                        else
                            op->operandFlags &= ~FirstRef;
                    }
                    break;
                }
                case 6:
                case KIND_PAS:
                    scanIndirect<false>(b, op);
                    break;
                }
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                int kind = op->kind;
                if (kind < 2)
                    continue;
                switch (kind) {
                case 2: {
                    tagSYM *root = op->sym->equiv;
                    int slot = root->slot;
                    if (slot >= 0) {
                        if (!SbvTestBit(b->defs, slot)) {
                            op->operandFlags |= FirstRef;
                            SbvSetBit(b->defs, slot);
                        } else {
                            op->operandFlags &= ~FirstRef;
                        }
                        if (root == op->sym && !SbvTestBit(b->uses, slot) &&
                            !(op->operandFlags & 0x2000) &&
                            (!excludedSymbols() || !SbvTestBit(excludedSymbols(), root->number)))
                            SbvSetBit(b->kills, slot);
                    }
                    break;
                }
                case 6:
                case KIND_PAS:
                    scanIndirect<true>(b, op);
                    break;
                }
            }
        }
        SbvCopy(b->liveIn, b->uses);
        SbvCopy(b->reachOut, b->defs);
    }

    // Backward liveness, followed by forward reaching definitions.
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->last; b; b = b->prev) {
            recycleWords(temp);
            for (Arc *a = b->outgoing; a; a = a->nextOut)
                merge<false>(temp, a->to->liveIn);
            if (!SbvCmp(temp, b->liveOut)) {
                changed = 1;
                SbvCopy(b->liveOut, temp);
                tagBV *uses = b->uses, *kills = b->kills, *in = b->liveIn;
                SbvCopy(in, b->liveOut);
                SbvMinus(in, kills);
                SbvOr(in, uses);
            }
        }
    } while (changed);

    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            recycleWords(temp);
            for (Arc *a = b->incoming; a; a = a->nextIn)
                merge<true>(temp, a->from->reachOut);
            if (!SbvCmp(temp, b->reachIn)) {
                changed = 1;
                SbvCopy(b->reachIn, temp);
                tagBV *out = b->reachOut, *defs = b->defs;
                SbvCopy(out, b->reachIn);
                SbvOr(out, defs);
            }
        }
    } while (changed);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        SbvAnd(b->liveIn, b->reachIn);
        SbvAnd(b->liveOut, b->reachOut);
    }
    SbvFree(temp);
}

static __forceinline void releaseSet(tagBV *set)
{
    if (set) {
        SbvFreeList(set);
        int pool = set->pool;
        set->nextFree = getState()->pools.vectors[pool];
        getState()->pools.vectors[pool] = set;
    }
}

// The last set of a block goes through the address of its list head.
static __forceinline void releaseLast(tagBV *set)
{
    if (set) {
        SbvFreeList(set);
        tagBV **head = &getState()->pools.vectors[set->pool];
        set->nextFree = *head;
        *head = set;
    }
}

// The assumption keeps the kind in a register for the compare.
static __forceinline unsigned char kindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

// Keep the two set paths distinct. The reverse source scan emits one call
// for a nonlocal use and another for a repeated local use.
static __forceinline void directUse(tagBV *live, tagBV *localUse, Tuple *op)
{
    int slot = op->sym->equiv->slot;
    if (slot >= 0) {
        if (!SbvTestBit(localUse, slot))
            SbvSetBit(live, slot);
        else if (!(op->operandFlags & FirstRef))
            SbvSetBit(live, slot);
    }
}

// Early uses have to be visible to the definitions on the same tuple.
// Only the final pass consults and releases the per-operand first-use set.
template<bool Early>
static __forceinline void indirectUse(tagBV *live, tagBV *localUse, Tuple *op, unsigned index)
{
    Slots it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0 && (Early || !contains(localUse, slot) ||
                          !(op->operandFlags & FirstRef) || !SbvTestBit(firstSlots(op), slot)))
            addSlot(live, slot);
        it.advance();
    }
    if (!Early && (op->operandFlags & FirstRef))
        SbvFree(firstSlots(op));
}

template<bool Early>
static __forceinline void scanUses(Tuple *src, tagBV *live, tagBV *localUse)
{
    for (Tuple *op = src; op; op = op->next) {
        int kind = op->kind;
        if (kind < 2)
            continue;
        switch (kind) {
        case 2:
            directUse(live, localUse, op);
            break;
        case 6:
        case KIND_PAS:
            indirectUse<Early>(live, localUse, op, pasIndex(op));
            break;
        }
    }
}

// @ 0x100d3980 open 90% regalloc: whole body; 48 local bytes versus 52. The original keeps the block in ebx, live in edi, and Slots::group in a slot everywhere (mov [slot],0); a volatile group gives those stores but loses as many other instructions. The rest is block order, which follows the profile
void StackPack::ComputeLiveOnDef(tagFUNC *func)
{
    tagBV *live = BvAllocPbv(StackPool);
    live->pool = StackPool;
    tagBV *localUse = BvAllocPbv(StackPool);
    localUse->pool = StackPool;
    tagBV *localDef = BvAllocPbv(StackPool);
    localDef->pool = StackPool;
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(allocated, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
        SbvOr(liveOnDef[bit], allocated);
        SbvClrBit(liveOnDef[bit], bit);
    }

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        SbvCopy(live, b->liveOut);
        tagBV *in = b->liveIn;
        SbvCopy(localUse, b->uses);
        SbvMinus(localUse, in);
        tagBV *reach = b->reachIn;
        SbvCopy(localDef, b->defs);
        SbvMinus(localDef, reach);
        for (Tuple *t = b->end; t != b->begin; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if ((t->kind == 21 && t->opcode == 0x555) || t->kind == 14 || t->opcode == 0x20c) {
                scanUses<true>(t->src, live, localUse);
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (kindOf(dst) == KIND_PAS)
                        indirectUse<true>(live, localUse, dst, dst->field_24);
                }
            }
            for (Tuple *def = t->dst; def; def = def->next) {
                int kind = def->kind;
                if (kind < 2)
                    continue;
                switch (kind) {
                case 2: {
                    tagSYM *sym = def->sym;
                    tagSYM *root = sym->equiv;
                    int slot = root->slot;
                    if (slot >= 0) {
                        SbvOr(liveOnDef[slot], live);
                        if ((sym == root || ((def->operandFlags & FirstRef) && SbvTestBit(localDef, slot))) &&
                            (!excludedSymbols() || !SbvTestBit(excludedSymbols(), root->number)))
                            SbvClrBit(live, slot);
                    }
                    break;
                }
                case 6:
                case KIND_PAS: {
                    // Accumulate the full indirect interference before removing
                    // any local definitions represented by this operand.
                    unsigned index = pasIndex(def);
                    Slots group(index);
                    while (group.p) {
                        int slot;
                        if (!group.current(slot))
                            continue;
                        if (slot >= 0) {
                            SbvOr(liveOnDef[slot], live);
                            addSlot(live, slot);
                        }
                        group.advance();
                    }
                    Slots kill(index);
                    while (kill.p) {
                        int slot;
                        if (!kill.current(slot))
                            continue;
                        if (slot >= 0 && (def->operandFlags & FirstRef) &&
                            SbvTestBit(localDef, slot) && SbvTestBit(firstSlots(def), slot))
                            SbvClrBit(live, slot);
                        kill.advance();
                    }
                    if (def->operandFlags & FirstRef)
                        SbvFree(firstSlots(def));
                    break;
                }
                }
            }
            if (t->opcode == 0x114 && kindOf(t->src) == 3) {
                int slot = t->src->sym->equiv->slot;
                if (slot >= 0)
                    SbvOr(liveOnDef[slot], live);
            }
            scanUses<false>(t->src, live, localUse);
        }
        releaseSet(b->liveIn);
        releaseSet(b->liveOut);
        releaseSet(b->reachIn);
        releaseSet(b->reachOut);
        releaseSet(b->uses);
        releaseSet(b->defs);
        releaseLast(b->kills);
    }
    SbvFree(live);
    SbvFree(localUse);
    SbvFree(localDef);
}
