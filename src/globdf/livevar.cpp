// build: ltcg /O2
// Backward liveness scan over each block, followed by region propagation.
#include "tuple.h"

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
};

void SbvCopy(tagBV *, tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

struct tagSYM {
    int field_0, field_4, field_8;
    tagSYM *base, *next;
    int field_14;
    void *definition;
    int field_1c;
    unsigned index;
    int size, offset;
};

struct tagBLOCK {
    int field_0;
    tagBLOCK *next;
    char pad_8[0x14];
    Tuple *first, *end;
    tagBV *live, *kill, *liveIn, *liveOut;
    tagBV *aliasKill, *aliasLive, *deadIn, *deadOut;
};

void SbvFreeList(tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void GdfKillSym(tagSYM *);

int WvmIsMBSpecialOverlap(tagSYM *, tagSYM *);
void GdfGenAliases(unsigned);
void GdfCalcLiveDead(tagBLOCK *, tagBLOCK *);

char *getmem(unsigned pool, unsigned bytes);

struct VectorState {
    char pad_0[0x450];
    tagSBV *first[47];
    tagSBV *last[47];
    char pad_5c8[0xdd4c - 0x5c8];
    tagBV *exitLive;
    int field_dd50;
    tagBV *live, *kill, *aliasKill, *aliasLive;
    char pad_dd64[0xdd74 - 0xdd64];
    tagBV *mask;
    char pad_dd78[0xde62 - 0xdd78];
    unsigned char skipFour, pad_de63[2], enableClass12;
    char pad_de66[0x123f4 - 0xde66];
    int checkSpecialOverlap;
};
__declspec(thread) VectorState tls_0;

// The original keeps the address of the thread state as a value of its own; the checked pointer gives it.
static __forceinline VectorState *State()
{
    VectorState *state = &tls_0;
    __assume(state != 0);
    return state;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

// Each step that stands in line has a number for its place (Site), so that every copy is a function of its own and has
// its own share of the profile (docs/forced/100d6bc0.txt).
template <int Site>
static __forceinline tagSBV *AllocateWord(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->first[pool];
    if (node) {
        State()->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        VectorState *state = State();
        state->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->last[pool] = end;
        end->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

template <int Site>
static __forceinline tagSBV *FindWord(tagBV *bv, unsigned base)
{
    for (tagSBV *word = bv->head; word; word = word->next) {
        if (word->firstBit < base)
            continue;
        if (word->firstBit == base)
            return word;
        break;
    }
    return 0;
}

template <int Site>
static __forceinline void SetBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *word = *link;
    while (word && word->firstBit < base) {
        link = &word->next;
        word = *link;
    }
    if (!word || word->firstBit != base) {
        word = AllocateWord<Site>(bv);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

template <int Site>
static __forceinline void ClearBit(tagBV *bv, unsigned index)
{
    tagSBV *word = FindWord<Site>(bv, index & ~63u);
    if (word) {
        word->bits &= BIT_clear_masks[index & 63];
        if (!word->bits)
            SbvFreeNode(bv, word);
    }
}

// As in query.cpp. The body stands here too because the caller keeps a value in edx over the call.
__declspec(noinline) int GdfShouldIgnoreSymInAliveVarAnalysis(tagSYM *sym)
{
    tagSYM *a = sym->base;
    tagSYM *b = a->base;
    tagSYM *c;
    if (b->field_4 && (c = (tagSYM *)a->field_4) && (c->index & 0x400))
        return 1;
    return 0;
}

// The switch reads the kind once and keeps it for the mask below.
static __forceinline unsigned char Kind(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->kind;
}

// Nonzero for the register kinds. The mask in a local, returned by value, keeps the full-width `and` of the original.
template <int Site>
static __forceinline int registerKindMask(unsigned kind)
{
    int bit = 1 << kind;
    int mask = bit & 6;
    if (!mask)
        return 0;
    return mask;
}

template <int Site>
static __forceinline bool HasDefinition(Tuple *op)
{
    return registerKindMask<Site>(op->kind) && op->sym->definition;
}

// An instruction's class word; its second byte says which form the instruction has.
struct ClassWord {
    unsigned char field_0, form;
};
static __forceinline unsigned char Form(Tuple *t)
{
    return ((ClassWord *)&t->field_24)->form;
}

static __forceinline void MarkUse(tagSYM *sym)
{
    if (GdfShouldIgnoreSymInAliveVarAnalysis(sym))
        return;
    unsigned index = sym->index;
    SetBit<1>(tls_0.live, index);
    ClearBit<2>(tls_0.kill, index);
    for (tagSYM *s = sym->base; s; s = s->next) {
        if (s == sym || (s->offset < sym->offset + sym->size && sym->offset < s->offset + s->size)) {
            index = s->index;                       // from here on the overlapping symbol's
            ClearBit<3>(tls_0.aliasKill, index);
            SetBit<4>(tls_0.aliasLive, index);
        }
        if (tls_0.checkSpecialOverlap && WvmIsMBSpecialOverlap(s, sym)) {
            SbvSetBit(tls_0.live, index);
            SbvClrBit(tls_0.kill, index);
        }
    }
}

// @ 0x100d6bc0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,57,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,39,40,60,58,59,41,42,43,44,45,46,47,48,49,50,51,52,53,54,61,62,55,56,63,64,65,66,67,68,69,70,71,72,38,73,74,75,76,77,78,79,82,83,84,85,86,80,81/87,88,89,90,91; lines docs/forced/100d6bc0.txt
void GdfLiveVariableAnalysis(tagBLOCK *region, tagBLOCK *start)
{
    tagBLOCK *end = region->next;
    for (tagBLOCK *b = start; b != end; b = b->next) {
        State()->live = b->live;
        State()->kill = b->kill;
        State()->aliasKill = b->aliasKill;
        State()->aliasLive = b->aliasLive;
        SbvFreeList(State()->live);
        SbvFreeList(State()->kill);
        SbvFreeList(State()->aliasKill);
        SbvFreeList(State()->aliasLive);
        SbvFreeList(b->liveIn);
        SbvFreeList(b->liveOut);
        SbvFreeList(b->deadIn);
        SbvFreeList(b->deadOut);
        if (!b->field_0)
            SbvCopy(b->liveOut, State()->exitLive);

        for (Tuple *t = b->end->prev; t != b->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == 0x529)
                continue;
            if (State()->skipFour && Form(t) == 4)
                continue;
            unsigned char form = Form(t);
            if (form == 1 || form == 2 || (form == 0x12 && !State()->enableClass12))
                continue;

            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                switch (dst->kind) {
                case 1:
                case 2:
                    if (!HasDefinition<1>(dst))
                        GdfKillSym(dst->sym);
                }
            }
            for (Tuple *src = t->src; src; src = src->next) {
                switch (Kind(src)) {
                case 1:
                case 2:
                    if (!HasDefinition<2>(src))
                        MarkUse(src->sym);
                    break;
                case 6:
                    GdfGenAliases(src->field_28);
                    break;
                case KIND_PAS:
                    GdfGenAliases(src->field_24);
                    break;
                case 3: case 4: case 5: case 7: case 8: case 9:
                    break;
                default:
                    __assume(0);
                }
            }
        }
        SbvAnd(State()->aliasKill, State()->mask);
    }
    GdfCalcLiveDead(region, start);
}
