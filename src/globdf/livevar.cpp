// build: /Ot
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
    char pad_0[0xc];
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
int GdfShouldIgnoreSymInAliveVarAnalysis(tagSYM *);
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
extern __declspec(thread) VectorState tls_0;

// The first node goes to the caller and the other nine replenish the pool.
static __forceinline tagSBV *AllocateWord(tagBV *v)
{
    int pool = v->pool;
    tagSBV *word = tls_0.first[pool];
    if (word)
        tls_0.first[pool] = word->next;
    else {
        word = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *last = word + 9;
        tls_0.first[pool] = word + 1;
        for (tagSBV *p = word + 1; p < last; ++p)
            p->next = p + 1;
        tls_0.last[pool] = last;
        last->next = 0;
    }
    word->next = 0;
    word->bits = 0;
    return word;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

static __forceinline tagSBV *FindWord(tagBV *v, unsigned base)
{
    for (tagSBV *word = v->head; word; word = word->next) {
        if (word->firstBit < base)
            continue;
        if (word->firstBit == base)
            return word;
        break;
    }
    return 0;
}

static __forceinline void SetBit(tagBV *v, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &v->head;
    tagSBV *word = *link;
    while (word && word->firstBit < base) {
        link = &word->next;
        word = *link;
    }
    if (!word || word->firstBit != base) {
        word = AllocateWord(v);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

static __forceinline void ClearBit(tagBV *v, unsigned index)
{
    tagSBV *word = FindWord(v, index & ~63u);
    if (word) {
        word->bits &= BIT_clear_masks[index & 63];
        if (!word->bits)
            SbvFreeNode(v, word);
    }
}

// An instruction's class, the byte above field_24's low one.
struct InstructionTuple : Tuple {
    unsigned char InstructionClass() const { return ((const unsigned char *)&field_24)[1]; }
};

static __forceinline int IsLeaf(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool HasDefinition(Tuple *op, unsigned char kind)
{
    return IsLeaf(kind) && op->sym->definition;
}

static __forceinline void MarkUse(tagSYM *sym)
{
    if (GdfShouldIgnoreSymInAliveVarAnalysis(sym))
        return;
    unsigned index = sym->index;
    SetBit(tls_0.live, index);
    ClearBit(tls_0.kill, index);
    for (tagSYM *s = sym->base; s; s = s->next) {
        if (s == sym || (s->offset < sym->offset + sym->size && sym->offset < s->offset + s->size)) {
            ClearBit(tls_0.aliasKill, s->index);
            SetBit(tls_0.aliasLive, s->index);
        }
        if (tls_0.checkSpecialOverlap && WvmIsMBSpecialOverlap(s, sym)) {
            SbvSetBit(tls_0.live, index);
            SbvClrBit(tls_0.kill, index);
        }
    }
}

// @ 0x100d6bc0 open 87% regalloc: with `speed on` the instructions agree but for registers and spills (tls base ebx, t edi, src ebx, prio src first brings most back; about 90 lines still differ, the two pool slow paths last); the original reads the alias index once (a local for s->index), which costs 2% in the plain build
void GdfLiveVariableAnalysis(tagBLOCK *region, tagBLOCK *start)
{
    tagBLOCK *end = region->next;
    for (tagBLOCK *b = start; b != end; b = b->next) {
        tls_0.live = b->live;
        tls_0.kill = b->kill;
        tls_0.aliasKill = b->aliasKill;
        tls_0.aliasLive = b->aliasLive;
        SbvFreeList(tls_0.live);
        SbvFreeList(tls_0.kill);
        SbvFreeList(tls_0.aliasKill);
        SbvFreeList(tls_0.aliasLive);
        SbvFreeList(b->liveIn);
        SbvFreeList(b->liveOut);
        SbvFreeList(b->deadIn);
        SbvFreeList(b->deadOut);
        if (!b->field_0)
            SbvCopy(b->liveOut, tls_0.exitLive);

        for (Tuple *t = b->end->prev; t != b->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == 0x529)
                continue;
            InstructionTuple *instr = (InstructionTuple *)t;
            if ((tls_0.skipFour && instr->InstructionClass() == 4) || instr->InstructionClass() == 1 ||
                instr->InstructionClass() == 2 || (instr->InstructionClass() == 0x12 && !tls_0.enableClass12))
                continue;

            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                unsigned char kind = dst->kind;
                if (kind >= 1 && kind <= 2 && !HasDefinition(dst, kind))
                    GdfKillSym(dst->sym);
            }
            for (Tuple *src = t->src; src; src = src->next) {
                // Only these kinds have live handlers in the compact dispatch table.
                unsigned char kind = src->kind;
                switch (kind) {
                case 1:
                case 2:
                    if (!HasDefinition(src, kind))
                        MarkUse(src->sym);
                    break;
                case 6:
                    GdfGenAliases(src->field_28);
                    break;
                case KIND_PAS:
                    GdfGenAliases(src->field_24);
                    break;
                case 3: case 4: case 5: case 7: case 8: case 9: case 10:
                    break;
                default:
                    __assume(0);
                }
            }
        }
        SbvAnd(tls_0.aliasKill, tls_0.mask);
    }
    GdfCalcLiveDead(region, start);
}
