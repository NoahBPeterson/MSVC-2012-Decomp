// build: /O2
// Number the tuple positions and solve the backward and forward data-flow equations.
#include "accessors.h"

CHECKED_READ(reg)

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *next; BitWord *words; };
    signed char pool;
};
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *root;
    char pad_10[0x10];
    unsigned regnum;
    int width, offset;
    char pad_2c[0xc];
    unsigned index;                              // 0x38
};
struct tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    unsigned type;
    int field_14;
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;
    union { tagSYM *reg; tagBLOCK *block; };     // 0x28
    int field_2c;
    Tuple *src, *dst;
};
struct Edge {
    Edge *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad[0x14];
    __int64 count;                               // 0x18, as in NColBuildHotZones
};
struct Loop { char pad[0x14]; tagBLOCK *first; };
struct tagBLOCK {
    char pad[8];
    Edge *pred, *succ;
    char pad_10[0xc];
    Tuple *first, *last;
    char pad_24[0x78];
    tagBV *dominators;                            // 0x9c
    char pad_a0[0xc];
    Loop *loop;
    int field_b0;
    tagHOTZONE *zone;
    unsigned number;
    short field_bc;
    short depth;                                  // 0xbe
};
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC { char pad[8]; Blocks *blocks; };
struct BlockData {
    tagBV *in, *out;
    char pad[8];
    tagBV *liveIn, *liveOut, *kill, *gen, *defs;  // 0x10..0x20
    unsigned first, depth, zoneDepth;             // 0x24..0x2c
    int field_30;
};
struct Life {
    int field_0;
    tagSYM *sym;
    char pad[0x38];
    unsigned first, last;                         // 0x40..0x44
    char pad_48[0x10];
    unsigned short width;                         // 0x58
    short field_5a;
};
struct Phys { tagSYM *reg; unsigned first, last; };
struct State {
    char pad[0x5c0];
    tagBV *freeLists[16];
    char pad_600[0xdcec - 0x600];
    int optimize;
    char pad_dcf0[0x10];
    int field_dd00;
    char pad_dd04[0xf638 - 0xdd04];
    Life *lifetimes;                             // 0xf638 relative to tls_8
    Phys *physical;
    BlockData *data;
    tagBLOCK **blocks;
    unsigned *blockOf;
    Tuple **tuples;
    char pad_f650[0x18];
    unsigned *depth, *zoneDepth;
    char pad_f670[0x34];
    tagHOTZONE *zones;
    char pad_f6a8[0x20];
    unsigned *regUses;
    char pad_f6cc[0x10734 - 0xf6cc];
    int field_10734;
};
extern __declspec(thread) State tls_8;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const BitWord BIT_masks[], BIT_clear_masks[];
char *getmem(unsigned, unsigned);
void NColPruneProblematicHotZones(tagHOTZONE *);
void SbvSetBit(tagBV *, unsigned long);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvUnionMinus(tagBV *, tagBV *, tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvFree(tagBV *);

static __forceinline State *GetState()
{
    State *state = &tls_8;
    __assume(state != 0);
    return state;
}

static __forceinline unsigned BlockOf(State *state, unsigned pos)
{
    unsigned *blockOf = state->blockOf;
    __assume(blockOf != 0);
    return blockOf[pos];
}

// The assertion after the read keeps it a load of its own (`mov al, [...] / cmp al, 1`).
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// An operand's size. As a member it is not widened when it is set, only where the narrower size is chosen.
struct OperandSize { unsigned short bytes; };

static __forceinline tagBV *NewSet(int pool = 8)
{
    tagBV *bv = GetState()->freeLists[pool];
    if (bv) {
        GetState()->freeLists[pool] = bv->next;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = (signed char)pool;
    return bv;
}

static __forceinline tagSBV *LowerBound(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63U;
    for (tagSBV *node = set->head; node; node = node->next)
        if (node->firstBit >= first)
            return node;
    return 0;
}

static __forceinline int Killed(tagBV *set, unsigned bit)
{
    tagSBV *node = LowerBound(set, bit);
    return node && node->firstBit == (bit & ~63U) && (node->bits & BIT_masks[bit & 63]);
}

static __forceinline void ClearBit(tagBV *set, unsigned bit)
{
    tagSBV *node = LowerBound(set, bit);
    if (node && node->firstBit == (bit & ~63U)) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(set, node);
    }
}

static __forceinline int Equal(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return false;
        right = right->next;
    }
    if (right)
        return false;
    return true;
}

// Keep the three regnum comparisons as separate memory reads in each of the
// numbering, definition and use walks. The qualifier models this codegen
// choice locally, without assuming the symbol table itself is volatile.
static __forceinline int IgnorePhys(tagSYM *root, const volatile tagSYM *reg)
{
    if (root->kind == 1)
        return 1;
    if (reg->regnum >= 0x161)
        return 1;
    return reg->regnum >= 0x53 && reg->regnum <= 0x57;
}

static __forceinline int GetExtent(State *state, Tuple *leaf, unsigned candidates, bool def,
                                    unsigned &bit, unsigned &first, unsigned &last)
{
    tagSYM *sym = leaf->sym->root;
    bit = sym->index;
    tagSYM *reg = leaf->reg;
    if (!reg) {
        Life *life = &state->lifetimes[bit];
        first = life->first;
        last = life->last;
    } else {
        if (IgnorePhys(sym, reg))
            return false;
        if (def)
            state->regUses[reg->root->regnum] = 0x7fffffff;
        Phys *phys = &state->physical[bit];
        first = phys->first;
        last = phys->last;
        bit += candidates;
    }
    return true;
}

// @ 0x10221640 open 97% regalloc: two registers and two spots are left. With `reg _size$1 ecx` and `reg _bv$1#1 ebx` (the work set) forced, only these differ: the original copies the blockOf pointer (mov eax, ecx) in the test of first against last, and does not fold the pool offset into the load in the second loop that copies a set (lea ecx / mov esi, [ecx + edi]). No single copyprop or cse line changes either; neither did 40 shapes of the two accessors.
void NColDoLiveness(tagFUNC *func, unsigned candidates, unsigned tupleCount)
{
    State *state = &tls_8;
    unsigned bytes = (tupleCount + 1) * sizeof(unsigned);
    state->blockOf = (unsigned *)getmem(8, bytes);
    state->tuples = (Tuple **)getmem(8, bytes);
    state->depth = (unsigned *)getmem(8, bytes);
    state->zoneDepth = (unsigned *)getmem(8, bytes);

    tagBV *kill = 0, *defs = 0, *gen = 0;
    unsigned block = -1;
    unsigned depth = 0, zoneDepth = 0, pos = 0;
    int switchBlock = 0;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        ++pos;
        state->tuples[pos] = t;
        state->blockOf[pos] = block;
        state->depth[pos] = depth;
        state->zoneDepth[pos] = zoneDepth;
        if (!(t->flags & 1)) {
            if (t->kind == 0x19 && t->block) {
                tagBLOCK *b = t->block;
                state->blockOf[pos] = ++block;
                BlockData *data = &state->data[block];
                data->first = pos;
                unsigned loopDepth = b->depth;
                depth = loopDepth < 5 ? loopDepth : 5;
                data->depth = depth;
                state->depth[pos] = depth;
                tagHOTZONE *zone = b->zone;
                if (switchBlock) {
                    tagBV *dom = state->blocks[block]->dominators;
                    if (dom->words[(unsigned)switchBlock >> 6] & BIT_masks[switchBlock & 63]) {
                        if (depth && zone && (int)b->loop->first->number <= switchBlock)
                            zone = zone->parent;
                    } else {
                        switchBlock = 0;
                    }
                }
                zoneDepth = (unsigned)(zone ? zone->count : 0);
                data->zoneDepth = zoneDepth;
                state->zoneDepth[pos] = zoneDepth;
            }
            continue;
        }
        if (t->kind == 0x13 && !switchBlock && state->optimize && !FWvmSafe.value)
            switchBlock = block;
        for (unsigned pass = 0; pass < 2; ++pass) {
            for (Tuple *leaf = pass == 0 ? t->dst : t->src; leaf; leaf = leaf->next) {
                if (leaf->kind != 1)
                    continue;
                tagSYM *root = leaf->sym->root;
                if (!Read_reg(leaf)) {
                    Life *life = &state->lifetimes[root->index];
                    if (!life->first) {
                        life->first = pos;
                        life->sym = root;
                    }
                    life->last = pos;
                    unsigned short old = life->width;
                    OperandSize size;
                    size.bytes = leaf->type & 0xfff;
                    // An unset width takes this operand's width. Otherwise keep the narrower one.
                    if (!old)
                        life->width = size.bytes;
                    else
                        life->width = old < size.bytes ? old : size.bytes;
                } else if (!IgnorePhys(root, Read_reg(leaf))) {
                    Phys *phys = &state->physical[root->index];
                    if (!phys->first)
                        phys->first = pos;
                    phys->last = pos;
                    tagSYM *old = phys->reg;
                    if (!old || (Read_reg(leaf)->offset <= old->offset
                                 && Read_reg(leaf)->offset + Read_reg(leaf)->width >= old->offset + old->width))
                        phys->reg = Read_reg(leaf);
                }
            }
        }
    }
    if (state->field_10734 == 2 && state->optimize && !FWvmSafe.value && state->field_dd00)
        NColPruneProblematicHotZones(state->zones);

    unsigned last = func->blocks->last->number;
    block = last;
    BlockData *exitBlock = &state->data[block];
    exitBlock->kill = NewSet();
    exitBlock->defs = NewSet();
    exitBlock->gen = NewSet();
    int any = 0;
    for (Tuple *t = func->blocks->last->last; t; t = t->prev) {
        if (!(t->flags & 1)) {
            if (t->kind == 0x19 && t->block && block) {
                BlockData *data = &state->data[--block];
                data->kill = kill = NewSet();
                data->defs = defs = NewSet();
                data->gen = gen = NewSet();
            }
            continue;
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            unsigned bit, first, lastPos;
            if (KindOf(leaf) != 1 || !GetExtent(state, leaf, candidates, true, bit, first, lastPos)
                || BlockOf(state, first) == BlockOf(state, lastPos))
                continue;
            any = 1;
            if (!Killed(kill, bit)) {
                SbvSetBit(kill, bit);
                SbvSetBit(defs, bit);
            }
            ClearBit(gen, bit);
        }
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            unsigned bit, first, lastPos;
            if (leaf->kind != 1 || !GetExtent(state, leaf, candidates, false, bit, first, lastPos)
                || BlockOf(state, first) == BlockOf(state, lastPos))
                continue;
            any = 1;
            if (!Killed(kill, bit))
                SbvSetBit(defs, bit);
            SbvSetBit(gen, bit);
        }
    }
    if (!any) {
        for (unsigned i = 0; i <= last; ++i) {
            BlockData *data = &state->data[i];
            data->in = NewSet();
            data->out = NewSet();
        }
        return;
    }

    for (unsigned i = 0; i <= last; ++i) {
        BlockData *data = &state->data[i];
        tagBV *src = data->gen;
        tagBV *copy = NewSet(src->pool);
        SbvCopy(copy, src);
        data->liveIn = copy;
        data->liveOut = NewSet();
    }
    tagBV *work = NewSet();
    int changed;
    do {
        changed = 0;
        for (unsigned i = last - 1; i; --i) {
            SbvFreeList(work);
            for (Edge *edge = state->blocks[i]->succ; edge; edge = edge->nextOut)
                SbvOr(work, state->data[edge->to->number].liveIn);
            BlockData *data = &state->data[i];
            if (!Equal(work, data->liveOut)) {
                SbvCopy(data->liveOut, work);
                SbvUnionMinus(data->liveIn, work, data->kill, data->gen);
                changed = 1;
            }
        }
    } while (changed);

    for (unsigned i = 0; i <= last; ++i) {
        BlockData *data = &state->data[i];
        data->in = NewSet();
        tagBV *src = data->defs;
        tagBV *copy = NewSet(src->pool);
        SbvCopy(copy, src);
        data->out = copy;
        SbvAnd(copy, data->liveOut);
    }
    do {
        changed = 0;
        for (unsigned i = 0; i <= last; ++i) {
            SbvFreeList(work);
            for (Edge *edge = state->blocks[i]->pred; edge; edge = edge->nextIn)
                SbvOr(work, state->data[edge->from->number].out);
            BlockData *data = &state->data[i];
            SbvAnd(work, data->liveIn);
            if (!Equal(work, data->in)) {
                SbvCopy(data->in, work);
                SbvUnionMinus(data->out, work, data->kill, data->defs);
                SbvAnd(data->out, data->liveOut);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(work);
}
