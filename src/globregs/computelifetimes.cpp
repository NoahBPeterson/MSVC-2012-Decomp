// build: /O2
// Number lifetimes while walking the block list and the tuples in reverse.
// The register pass uses both candidate numbers and lifetime numbers here.
#include "tuple.h"
#include "accessors.h"

// Fields the original reads again at each use.
CHECKED_READ(pasCount)
CHECKED_READ(offset)
CHECKED_READ(head)
CHECKED_READ(current)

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

struct Lifetime {
    Lifetime *next;
    tagBV *numbers;
};

// Kind 0xd keeps its chosen register here. The other candidates own
// a list of groups and link through prev and tagSYM::nextLive.
struct Candidate {
    unsigned long number;
    tagBV *aliases;
    int field_8;
    union { Lifetime *groups; tagSYM *reg; };
    tagSYM *prev;
    int current;
};

struct PasMember {
    PasMember *next;
    tagSYM *sym;
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *first;
    tagSYM *next;
    char pad_14[0x10];
    int size;
    int offset;
    char pad_2c[8];
    tagSYM *nextLive;
    union { Candidate *candidate; PasMember *members; };
    tagSYM *base;
    char pad_40[0x24];
};

struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};

struct SymbolTable {
    char pad_0[0x10];
    SymbolPage *pages;
};

struct PasEntry {
    unsigned index;
    char pad_4[12];
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
};

struct LoopInfo {
    char pad_0[0x38];
    tagBV *refs;
};

struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *in;
    char pad_c[0x10];
    Tuple *stop;
    Tuple *last;
    char pad_24[8];
    tagBV *gen;
    tagBV *use;
    tagBV *kill;
    tagBV *reachIn;
    tagBV *reachOut;
    tagBV *numbersIn;
    tagBV *numbersOut;
    tagBV *liveIn;
    tagBV *liveOut;
    char pad_50[0x5c];
    LoopInfo *loop;
};

static_assert(sizeof(tagSYM) == 0x64, "symbol table stride");
static_assert(sizeof(tagSBV) == 0x10, "sparse node stride");

struct RegisterState {
    char pad_8[0x450 - 8];
    VectorPools pools;
    char pad_684[0xdf34 - 0x684];
    tagSYM dummy;
    char pad_df98[0xebf0 - 0xdf98];
    PasMember **pas;
    char pad_ebf4[0xec1c - 0xebf4];
    PasEntry *indices;
    char pad_ec20[0xec30 - 0xec20];
    tagSYM *firstPas;
    tagSYM *secondPas;
    char pad_ec38[0xec48 - 0xec38];
    unsigned pasCount;
    char pad_ec4c[0x11534 - 0xec4c];
    SymbolTable *symbols;
};
struct ThreadBlock {
    char pad_0[8];
    RegisterState state;
};
extern __declspec(thread) ThreadBlock tls_0;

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

// The assertion on the state pointer keeps its address in a register, as in the original.
static __forceinline RegisterState *State()
{
    RegisterState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline void releaseNodes(tagBV *bv)
{
    if (bv->head) {
        RegisterState *state = &tls_0.state;
        __assume(state != 0);
        int pool = bv->pool;
        if (state->pools.first[pool])
            state->pools.last[pool]->next = bv->head;
        else
            state->pools.first[pool] = bv->head;
        for (tagSBV *p = bv->head; p; p = p->next) {
            if (!p->next) {
                State()->pools.last[pool] = p;
                break;
            }
        }
        bv->head = 0;
    }
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

void SbvAnd(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvSetAll(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSBV *SbvAddNode(tagBV *, tagSBV *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
int NewLifetime(tagSYM *, int);
static tagSYM *AddSymToList(tagSYM *, tagSYM *);
// The original has SetUpSyms (0x10053a80) in the same file, so the compiler
// knows that it does not keep the address of the counter. This body stands in for it.
static __declspec(noinline) tagSYM *SetUpSyms(tagSYM *active, tagBV *live, tagBV *numbers, int *number)
{
    *number += live->pool + numbers->pool;
    return active;
}

static __forceinline bool isEmpty(tagBV *bv)
{
    return bv->head == 0;
}

static __forceinline void recycleVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = State()->pools.vectors[pool];
    State()->pools.vectors[pool] = bv;
}

// The last of the three sets that go back does so through the thread variable itself: the original has
// lea ecx, [eax*4+5C8h] there, where State() gives lea ecx, [eax*4+5C0h] and [edi+ecx+8].
static __forceinline void recycleDirect(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = tls_0.state.pools.vectors[pool];
    tls_0.state.pools.vectors[pool] = bv;
}

static __forceinline void freeSet(tagBV *bv)
{
    if (bv) {
        releaseNodes(bv);
        recycleVector(bv);
    }
}

static __forceinline void freeSetDirect(tagBV *bv)
{
    if (bv) {
        releaseNodes(bv);
        recycleDirect(bv);
    }
}

static __forceinline void freeVector(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        bv->nextFree = State()->pools.vectors[bv->pool];
        State()->pools.vectors[bv->pool] = bv;
    }
}

static __forceinline void copyNodes(tagBV *dst, tagBV *src)
{
    tagSBV *node = dst->head;
    tagSBV *prev = node;
    for (tagSBV *p = src->head; p; p = p->next) {
        if (node) {
            prev = node;
            node = node->next;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = p->firstBit;
        prev->bits = p->bits;
    }
    while (node) {
        tagSBV *next = node->next;
        SbvFreeNode(dst, node);
        node = next;
    }
}

static __forceinline tagSBV *findNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->head;
    for (; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline unsigned char testBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = findNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline void clearBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = findNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

// The bit-vector helpers below stand in the code more than once, and each copy has its own counts in the profile.
// `place` only keeps those copies apart.
template <int place> static __forceinline tagSBV *ensureNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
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
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

template <int place> static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    ensureNode<place>(bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline void markBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline tagSBV *findFrom(tagBV *bv, tagSBV *node, unsigned long first)
{
    if (first < bv->head->firstBit)
        return 0;
    if (!node)
        node = bv->head;
    for (; node; node = node->next)
        if (node->firstBit == first)
            return node;
    return 0;
}

static __forceinline bool anyCommon(tagBV *a, tagBV *b)
{
    tagSBV *right = 0;
    if (a->head && b->head) {
        for (tagSBV *left = a->head; left; left = left->next) {
            right = findFrom(b, right, left->firstBit);
            if (right && (left->bits & right->bits))
                return true;
        }
    }
    return false;
}

// Keep the candidate bits in the live sets. The other bits remain available
// in the old reaching-set slots until every block has been visited.
static __forceinline void partitionSets(tagBLOCK *first, int count)
{
    tagBV *mask = newSet();
    SbvSetAll(mask, count);
    for (tagBLOCK *b = first; b; b = b->next) {
        if (!b->reachIn) {
            b->reachIn = newSet();
            b->reachOut = newSet();
            b->use = newSet();
            b->kill = newSet();
        } else {
            freeSet(b->gen);
            b->gen = 0;
            SbvFreeList(b->use);
            SbvFreeList(b->kill);
        }
        copyNodes(b->reachIn, b->liveIn);
        SbvMinus(b->reachIn, mask);
        SbvAnd(b->liveIn, mask);
        copyNodes(b->reachOut, b->liveOut);
        SbvMinus(b->reachOut, mask);
        SbvAnd(b->liveOut, mask);
    }
    SbvFree(mask);
}

static __forceinline void pruneAliases()
{
    for (SymbolPage *page = tls_0.state.symbols->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind == 0x10 || !sym->candidate || !sym->candidate->aliases)
                continue;
            for (tagSYM *s = sym->first; s; s = s->next) {
                Candidate *c = s->candidate;
                if (c && c->number && !c->field_8)
                    clearBit(sym->candidate->aliases, c->number);
            }
            if (isEmpty(sym->candidate->aliases)) {
                freeVector(sym->candidate->aliases);
                sym->candidate->aliases = 0;
            }
        }
    }
}

// The bodies of NewLifetime and AddSymToList, which useOperands has inline.
static __forceinline int newLifetime(tagSYM *sym, int number)
{
    Lifetime *lt = (Lifetime *)getmem(8, sizeof(Lifetime));
    lt->numbers = newSet();
    setBit<1>(lt->numbers, number);
    lt->next = sym->candidate->groups;
    sym->candidate->groups = lt;
    sym->candidate->current = number;
    return number + 1;
}

static __forceinline tagSYM *addSymToList(tagSYM *list, tagSYM *sym)
{
    sym->nextLive = list;
    if (list)
        list->candidate->prev = sym;
    sym->candidate->prev = 0;
    return sym;
}

// The original has AddSymToList (0x101ad3c0) in the same file, so the compiler knows that
// it leaves edx alone. Its proven text is in src/globregs/lists.cpp.
static __declspec(noinline) tagSYM *AddSymToList(tagSYM *list, tagSYM *sym)
{
    return addSymToList(list, sym);
}

static __forceinline void endLifetime(tagSYM *&active, tagSYM *sym)
{
    sym->candidate->current = 0;
    if (sym == active) {
        active = sym->nextLive;
        if (active)
            active->candidate->prev = 0;
    } else {
        sym->candidate->prev->nextLive = sym->nextLive;
        if (sym->nextLive)
            sym->nextLive->candidate->prev = sym->candidate->prev;
    }
}

static __forceinline bool hasOverlaps(tagSYM *sym)
{
    return sym->first->next != 0;
}

static __forceinline bool covers(tagSYM *a, tagSYM *b)
{
    return a->offset <= b->offset && a->offset + a->size >= b->offset + b->size;
}

// A write kills the covered aliases, including narrower ones at the same
// displacement. A partial register definition can keep its number active.
// At this stage the tuple slot also used for ud_link holds a lifetime number.
static __forceinline void defineOperands(Tuple *dst, tagBV *use, tagBV *kill, tagSYM *&active, int &number)
{
    for (; dst; dst = dst->next) {
        tagSYM *sym;
        if (dst->kind == KIND_REG) {
            if (dst->reg != &tls_0.state.dummy)
                continue;
            sym = dst->sym;
            if (sym->base)
                sym = sym->base;
            if (sym->kind == 0xd) {
                dst->reg = sym->candidate->reg;
                dst->ud_link = 0;
                continue;
            }
            if (!sym->candidate->current) {
                number = NewLifetime(sym, number);
                active = AddSymToList(active, sym);
            }
            dst->ud_link = (Tuple *)sym->candidate->current;
            if (!(dst->operandFlags & 15))
                endLifetime(active, sym);
            clearBit(use, sym->candidate->number);
            setBit<2>(kill, sym->candidate->number);
            if (!hasOverlaps(sym))
                continue;
        } else if (dst->kind == 2) {
            sym = dst->sym;
            if (sym->candidate && sym->candidate->number) {
                SbvClrBit(use, sym->candidate->number);
                markBit(kill, sym->candidate->number);
            }
            if (!hasOverlaps(sym))
                continue;
        } else {
            continue;
        }

        for (tagSYM *s = sym->first; s; s = s->next) {
            if (sym != s && covers(sym, s) &&
                s->candidate && s->candidate->number) {
                SbvClrBit(use, s->candidate->number);
                SbvSetBit(kill, s->candidate->number);
            }
        }
    }
}

// A PAS may name the special symbols that stand for a list of members.
// Resume the original PAS after walking that list.
static __forceinline void usePas(unsigned index, tagBV *use, tagBV *loopRefs)
{
    if (index >= Read_pasCount(&tls_0.state))
        index = tls_0.state.indices[index - Read_pasCount(&tls_0.state)].index;
    PasMember *resume = 0;
    PasMember *item = tls_0.state.pas[index];
    while (item) {
        tagSYM *sym = item->sym;
        if (sym->kind == 0xc) {
            resume = item;
            item = sym->members;
            if (!item) {
                item = resume->next;
                continue;
            }
            sym = item->sym;
        }
        if (sym->candidate && sym->candidate->aliases) {
            SbvOr(use, sym->candidate->aliases);
            if (loopRefs)
                SbvOr(loopRefs, sym->candidate->aliases);
        }
        item = item->next;
        if (!item && resume) {
            item = resume->next;
            resume = 0;
        }
    }
}

static __forceinline void useOperands(Tuple *src, tagBV *use, tagBV *loopRefs, tagSYM *&active, int &number)
{
    for (; src; src = src->next) {
        unsigned index;
        switch (src->kind) {
        case KIND_REG: {
            if (src->reg != &tls_0.state.dummy)
                continue;
            tagSYM *sym = src->sym;
            if (sym->base)
                sym = sym->base;
            if (sym->kind == 0xd) {
                ++sym->candidate->current;
                src->reg = sym->candidate->reg;
                src->ud_link = 0;
                continue;
            }
            if (Read_current(sym->candidate)) {
                src->ud_link = (Tuple *)sym->candidate->current;
            } else {
                number = newLifetime(sym, number);
                active = addSymToList(active, sym);
                src->ud_link = (Tuple *)sym->candidate->current;
            }
            continue;
        }
        case 2: {
            tagSYM *sym = src->sym;
            for (tagSYM *s = sym->first; s; s = s->next) {
                if (sym == s || (Read_offset(sym) < s->offset + s->size && s->offset < Read_offset(sym) + sym->size)) {
                    if (s->candidate && s->candidate->number && s->candidate->field_8 > 0) {
                        SbvSetBit(use, s->candidate->number);
                        if (loopRefs)
                            SbvSetBit(loopRefs, s->candidate->number);
                    }
                }
            }
            continue;
        }
        case 6:
            index = src->field_28;
            break;
        case KIND_PAS:
            index = src->field_24;
            break;
        default:
            continue;
        }
        usePas(index, use, loopRefs);
    }
}

// The first incoming set is a copy. Later visits coalesce the current
// lifetime with the group already represented at the predecessor.
static __forceinline void joinLifetimes(tagSYM *active, tagBV *out)
{
    for (tagSYM *sym = active; sym; sym = sym->nextLive) {
        Candidate *c = sym->candidate;
        Lifetime **link = &c->groups;
        Lifetime *match = *link;
        while (match && !anyCommon(match->numbers, out))
            match = match->next;
        if (!match) {
            markBit(out, c->current);
            continue;
        }

        tagBV *numbers = match->numbers;
        unsigned long bit = c->current;
        if (testBit(numbers, bit))
            continue;
        for (;;) {
            Lifetime *current = *link;
            if (SbvTestBit(current->numbers, bit))
                break;
            link = &current->next;
        }
        SbvOr(numbers, (*link)->numbers);
        *link = (*link)->next;
    }
}

static __forceinline void addAliases(tagBV *use, PasMember *member)
{
    for (; member; member = member->next) {
        Candidate *c = member->sym->candidate;
        if (c && c->aliases)
            SbvOr(use, c->aliases);
    }
}

// @ 0x10057000 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,18,19,20,21,22,13,14,23,24,25,26,27,15,16,17,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,52,53,54,55,56,57,118,119,120,121,122,58,59,60,61,62,63,64,65,66,67,68,69,70,206,207,208,215,216,71,72,73,74,75,76,77,253,78,79,80,81,82,83,84,151,152,153,51,106,107,108,110,111,114,115,154,155,156,157,159,160,47,48,49,50,112,113,116,117,210,211,212,213,214,231,232,233,234,235,237,238,85,86,87,88,89,90,91,92,97~,245,124,125,126,98,99,100,101,102,103,104,105,248,249,123,165,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,147,148,272,273,276,275,143,144,145,146,161,162,163,164,149,150,201,202,166,236,239,240,222,223,224,228,229,226,227,230,225,241,242,243,254,257,200,196,197,198,199,158,109,167,168,169,170,171,172,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,217,218,219,220,93,94,95,96,244~,221,209,250,251,246,259,247,255,258,173,174,175,271,256,267,265,252~,270,274,260,266,203/204,205,262,263,264,268,269,261; counts entry=5178 fill L13#1=32587/4170 @23=0 @24=36757 L15#1=68446/104062 @21=36757 @22=135751 @43=18789 @44=17968 @51=5178 @52=31579 L29#1=14254/27297 L31#1=10047/31504 @49=31579 @50=9972 L36#1=31579/5178 L39#1=27297/4282 L47#1=24297/3000 @41=17968 @42=57297 L60#1=5178/31579 @79=596 @80=3686 @77=3686 @78=12207 L42#1=4207/75; ftail L0#3 off; ftail L17#6 off; swap 581; swap 582; prio _state$1#3 first; reg _bv$1#10 ebx; prio _connected$1#1 last; reg _link$1#8 eax; prio _numbers$1#1 first; prio _bit$1#1 first; prio _b$1#2 250; prio _s$1#5 last; prio _left$1#1 first; reg _left$1#1 edx; reg _edge$1#1 ebx; prio _right$1#1 first; reg _right$1#1 esi; prio t3142#1 last; prio t3141#1 last; reg _pool$1#6 ebx; prio t3201#1 last; reg t3201#6 ecx; reg s3587#1 eax; prio s3516#1 last; lines docs/forced/10057000.txt
int ComputeLifetimes(tagBLOCK *entryBlock, int count)
{
    partitionSets(entryBlock, count);
    pruneAliases();

    tagBV *extra = newSet();
    tagSYM *active = 0;
    int number = 1;
    entryBlock->numbersOut = newSet();
    tagBLOCK *b = entryBlock;
    for (;;) {
        tagBV *kill = b->kill;
        tagBV *use = b->use;
        tagBV *loopRefs = b->loop ? b->loop->refs : 0;
        for (Tuple *t = b->last; t != b->stop; t = t->prev) {
            if (t->flags & TUPLE_IS_INSTR) {
                defineOperands(t->dst, use, kill, active, number);
                useOperands(t->src, use, loopRefs, active, number);
            }
        }

        tagBV *in = b->numbersIn = newSet();
        for (tagSYM *s = active; s; s = s->nextLive)
            setBit<3>(in, s->candidate->current);

        tagBLOCK *next = b->next;
        int connected = 0;
        for (tagARC *edge = b->in; edge; edge = edge->nextIn) {
            tagBLOCK *pred = edge->from;
            if (pred == next)
                connected = 1;
            if (!pred->numbersOut)
                pred->numbersOut = cloneSet(in);
            else
                joinLifetimes(active, pred->numbersOut);
        }
        if (!next)
            break;

        if (!connected) {
            for (tagSYM *s = active; s; s = s->nextLive)
                s->candidate->current = 0;
            if (!next->numbersOut)
                next->numbersOut = newSet();
            active = SetUpSyms(0, next->reachOut, next->numbersOut, &number);
        } else {
            tagBV *reachOut = next->reachOut;
            if (!SbvCmp(b->reachIn, reachOut)) {
                SbvCopy(extra, reachOut);
                SbvMinus(extra, b->reachIn);
                active = SetUpSyms(active, extra, next->numbersOut, &number);
            }
        }
        b = next;
    }
    SbvFree(extra);

    tagBV *use = entryBlock->use;
    addAliases(use, tls_0.state.firstPas->members);
    addAliases(use, tls_0.state.secondPas->members);
    for (b = entryBlock; b; b = b->next) {
        freeSet(b->reachIn);
        b->reachIn = b->liveIn;
        b->liveIn = 0;
        freeSetDirect(b->reachOut);
        b->reachOut = b->liveOut;
        b->liveOut = 0;
    }
    return number;
}
