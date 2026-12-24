// build: ltcg /O2 /Oy-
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
    char field_67c[0xe594];
    tagBV *excluded;            // 0xec18 of the block
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

// As in BvAllocPbv the pools are addressed relative to the thread state.
static __forceinline ThreadState *getState()
{
    ThreadState *s = &tls_0.state;
    __assume(s != 0);
    return s;
}

// Read again at each use, like the other fields of the thread state.
static __forceinline tagBV *excludedSymbols()
{
    tagBV **set = &tls_0.state.excluded;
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

// The number At of this and the later helpers names the place of use and does nothing else: each place then has a copy of
// its own, with its own branch counts, as the profile of the original has them.
template<int At>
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

template<int At>
static __forceinline bool contains(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->firstBit >= first)
            return p->firstBit == first && (p->bits & BIT_masks[bit & 63]) != 0;
    }
    return false;
}

template<int At>
static __forceinline tagSBV *findOrInsert(tagBV *set, unsigned long first)
{
    tagSBV **link = &set->head;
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
    p->next = *link;
    *link = p;
    return p;
}

template<int At>
static __forceinline void addSlot(tagBV *set, unsigned long slot)
{
    findOrInsert<At>(set, slot & ~63UL)->bits |= BIT_masks[slot & 63];
}

// A points-at set can include one level of grouped symbols. Resume the
// outer list when the last member of a group has been visited.
template<int At>
struct Slots {
    tagPAS *p, *group;

    __forceinline Slots(unsigned index) : p(ItfGetPas(index)), group(0) {}

    __forceinline bool current(int &slot) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            group = p;
            p = sym->members;
            if (!p) {
                // An empty group: on to the next entry. The group stays
                // saved until advance reaches the end of the list.
                p = group->next;
                return false;
            }
            sym = p->sym;
        }
        slot = sym->slot;
        return true;
    }

    __forceinline void advance() {
        p = p->next;
        if (!p && group) {
            tagPAS *next = group->next;
            group = 0;
            p = next;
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
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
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

// Forward in this and the next helpers: used by the forward pass, false in the backward one.
template<bool Forward>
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

// Only the forward pass has the allocation in line when it copies into a shorter set.
template<bool Forward> static __forceinline tagSBV *newNode(tagBV *bv);
template<> __forceinline tagSBV *newNode<false>(tagBV *bv) { return SbvAlloc(bv); }
template<> __forceinline tagSBV *newNode<true>(tagBV *bv) { return allocateNode(bv); }

// The nodes that dst has are used again; missing ones are added and those left over are freed.
template<bool Forward>
static __forceinline void copyWords(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (!p) {
            prev = insertAfter<Forward>(dst, prev, newNode<Forward>(dst));
        } else {
            prev = p;
            p = p->next;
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
                node->firstBit = base;
                node->next = p;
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

// Gives the whole list back to the pool; the walk finds its last node.
template<bool Forward>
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

static __forceinline void scanIndirectUse(tagBLOCK *b, Tuple *op)
{
    unsigned index = pasIndex<0>(op);
    op->operandFlags &= ~FirstRef;
    Slots<0> it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0 && !contains<0>(b->kills, slot)) {
            addSlot<0>(b->uses, slot);
            if (!contains<1>(b->defs, slot)) {
                if (!(op->operandFlags & FirstRef)) {
                    op->operandFlags |= FirstRef;
                    op->ud_link = (Tuple *)newSet();
                }
                addSlot<1>(firstSlots(op), slot);
            }
        }
        it.advance();
    }
}

static __forceinline void scanIndirectDef(tagBLOCK *b, Tuple *op)
{
    unsigned index = pasIndex<1>(op);
    op->operandFlags &= ~FirstRef;
    Slots<1> it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0 && !contains<2>(b->defs, slot)) {
            addSlot<2>(b->defs, slot);
            if (!(op->operandFlags & FirstRef)) {
                op->operandFlags |= FirstRef;
                op->ud_link = (Tuple *)newSet();
            }
            addSlot<3>(firstSlots(op), slot);
        }
        it.advance();
    }
}

// @ 0x100d4540 forced 0,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,200,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,65,66,67,68,69,70,71,72,73,117,75,76,79,80,81,82,83,84,94,95,96,97,98,118,119,174,175,120,123,124,125,126,127,128,121,122,171,172,173,77,78,85,86,87,88,89,135,136,137,138,150,151,152,176,177,178,139,187,190,191,192,209,140,157,141,142,144,145,146,147,148,149,188,189,64,109,110,111,112,113,114,115,116,205,206,207,154,155,99,100,101,102,103,104,105,106,201,202,203,107,131,132,133,134,182,108,74,170,162,163,164,165,166,167,168,214,169,180,181,208,129,130,199~,212,90,91,92,158,159,184,185,179,153,186,183,156,143,193,160,161,2,93,213~,211,204,194,195,196,197,198,210/215,216,217,218,219,220; lines docs/forced/100d4540.txt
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
                    scanIndirectUse(b, op);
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
                    scanIndirectDef(b, op);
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
            recycleWords<false>(temp);
            for (Arc *a = b->outgoing; a; a = a->nextOut)
                merge<false>(temp, a->to->liveIn);
            tagBV *liveOut = b->liveOut;
            if (!SbvCmp(temp, liveOut)) {
                changed = 1;
                SbvCopy(liveOut, temp);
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
            recycleWords<true>(temp);
            for (Arc *a = b->incoming; a; a = a->nextIn)
                merge<true>(temp, a->from->reachOut);
            tagBV *reachIn = b->reachIn;
            if (!SbvCmp(temp, reachIn)) {
                changed = 1;
                SbvCopy(reachIn, temp);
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
        tagBV **head = &tls_0.state.pools.vectors[set->pool];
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

// A use makes the slot live, except the first use of a slot in localUse: those are used in the block but no definition
// reaches them. The early pass has one call for both cases, the final pass one for each.
template<bool Early>
static __forceinline void directUse(tagBV *live, tagBV *localUse, Tuple *op)
{
    int slot = op->sym->equiv->slot;
    if (slot >= 0) {
        if (Early) {
            if (!SbvTestBit(localUse, slot) || !(op->operandFlags & FirstRef))
                SbvSetBit(live, slot);
        } else if (!SbvTestBit(localUse, slot)) {
            SbvSetBit(live, slot);
        } else if (!(op->operandFlags & FirstRef)) {
            SbvSetBit(live, slot);
        }
    }
}

// Every slot of a points-at set becomes live.
template<int At>
static __forceinline void indirectUse(tagBV *live, unsigned index)
{
    Slots<At> it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0)
            addSlot<At>(live, slot);
        it.advance();
    }
}

// The same rule for a points-at set. Only the final pass looks at the operand's set of first uses, and releases it.
static __forceinline void indirectFinalUse(tagBV *live, tagBV *localUse, Tuple *op, unsigned index)
{
    Slots<6> it(index);
    while (it.p) {
        int slot;
        if (!it.current(slot))
            continue;
        if (slot >= 0 && (!contains<3>(localUse, slot) ||
                          !(op->operandFlags & FirstRef) || !SbvTestBit(firstSlots(op), slot)))
            addSlot<6>(live, slot);
        it.advance();
    }
    if (op->operandFlags & FirstRef)
        SbvFree(firstSlots(op));
}

// Early uses have to be visible to the definitions on the same tuple.
static __forceinline void scanEarlyUses(Tuple *src, tagBV *live, tagBV *localUse)
{
    for (Tuple *op = src; op; op = op->next) {
        int kind = op->kind;
        if (kind < 2)
            continue;
        switch (kind) {
        case 2:
            directUse<true>(live, localUse, op);
            break;
        case 6:
        case KIND_PAS:
            indirectUse<4>(live, pasIndex<2>(op));
            break;
        }
    }
}

static __forceinline void scanFinalUses(Tuple *src, tagBV *live, tagBV *localUse)
{
    for (Tuple *op = src; op; op = op->next) {
        int kind = op->kind;
        if (kind < 2)
            continue;
        switch (kind) {
        case 2:
            directUse<false>(live, localUse, op);
            break;
        case 6:
        case KIND_PAS:
            indirectFinalUse(live, localUse, op, pasIndex<3>(op));
            break;
        }
    }
}

// @ 0x100d3980 forced 0,1,2,3,4,5,6,7,8,9,13,17,18,19,20,21,140,25,26,27,28,29,164,30,165,31,166,32,167,33,168,34,169,35,141,36,37,22,23,24,38,59,40,41,48,56,57,58,60,44,45,46,49,52,53,170,171,110,111,54,55,42,47,10,11,12,78,109,80,81,82,85,86,87,108,90,88,91,92,93,96,99,100,101,14,15,16,183,174,175,176,185,177,97,98,179,180,184,178,83,84,94,95,39,102,103,107,115,116,117,118,130,131,104,105,106,146,147,148,149,152,153,154,113,161,162,163,114,155,156,157,158,159,160,150,151,119,120,121,127,128,136,137,138,129,122,123,124,135,125,134,126,132,133,73,74,75,76,50,64,65,67,61,62,63,70,71,72,188,79,43,144,145,186,187,77,51~,66,68,69,172,173,139~,142,143,181,190,182,89,112,191,189~/192,193; lines docs/forced/100d3980.txt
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
                scanEarlyUses(t->src, live, localUse);
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (kindOf(dst) == KIND_PAS)
                        indirectUse<5>(live, dst->field_24);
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
                    unsigned index = pasIndex<4>(def);
                    Slots<2> group(index);
                    while (group.p) {
                        int slot;
                        if (!group.current(slot))
                            continue;
                        if (slot >= 0) {
                            SbvOr(liveOnDef[slot], live);
                            addSlot<7>(live, slot);
                        }
                        group.advance();
                    }
                    Slots<3> kill(index);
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
            scanFinalUses(t->src, live, localUse);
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
