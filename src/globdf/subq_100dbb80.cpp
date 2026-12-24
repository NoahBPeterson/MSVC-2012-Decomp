// build: ltcg /O2
// Forward substitution of single-definition, single-use values: when an instruction defines a variable whose one
// use can be moved to, both are renamed to a new register; then the sets of the backward scan are brought up to date
// for the instruction's destinations and sources.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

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

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base, *next;            // 0x0c: the first of the symbols that share storage, the next of them
    int field_14;
    Tuple *definition;              // 0x18
    int field_1c;
    unsigned index;                 // 0x20: its bit in the sets
    int size, offset;               // 0x24
    char field_2c[0xc];
    unsigned char live, used;       // 0x38: kept here instead of in the sets when there is a definition
    unsigned short flags;           // 0x3a
    char field_3c[0x20];
    Tuple *candidate;               // 0x5c: the instruction of the use found last
    Tuple *use;                     // 0x60: its operand
};

enum { TUPLE_GC_POINTER = 0x80 };   // Tuple::flags

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;          // 0x1c
    unsigned short line, field_22;
    union { unsigned pas; tagSYM *sym; };           // 0x24
    union { unsigned memoryPas; tagSYM *reg; };     // 0x28
    int field_2c;
    Tuple *src, *dst;               // 0x30: a memory operand's base and index
    void set_isGcPtrRef(unsigned char on);
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void UnlinkMemRefRegs(Tuple *, Tuple *);
};

// What a new register operand is made of; its table of virtual functions is the original's.
class TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[12];
    unsigned short line, field_22;
    __forceinline TupleBase(unsigned char k) : kind(k) {}
};
class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    __forceinline RegTuple() : TupleBase(1) {}
};

struct ThreadState {
    char pad_0[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    char pad_5c0[0x7a4 - 0x5c0];
    Tuple *freeRegs;                // 0x7a4
    char pad_7a8[0xdd7c - 0x7a8];
    unsigned char field_dd7c;
    char pad_dd7d[0x123ec - 0xdd7d];
    int checkSpecialOverlap;        // 0x123ec
};
struct ThreadBlock {
    char pad_0[8];                  // another module's
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

char *getmem(unsigned pool, unsigned size);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
tagSYM *SymMakeTmpReg(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void GCSetPtrRefTuple(Tuple *);
void GdfSetAliasSymsLive(unsigned, tagBV *, tagBV *);
int ItfMovableInRange(Tuple *, Tuple *, Tuple *);
bool SduTypesCompatible(TupleType, TupleType);
int WvmIsMBSpecialOverlap(tagSYM *, tagSYM *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// ---- sparse bit vectors ----

// Site numbers the places that have one of these steps in line. It makes a function of its own of every copy, so that
// each can have its own guessed share of the profile (docs/forced/100dbb80.txt); it changes nothing else.
template <int Site>
static __forceinline tagSBV *AllocateWord(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->first[pool];
    if (node) {
        State()->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        State()->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->last[pool] = end;
        end->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void FreeWord(tagBV *bv, tagSBV *node)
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
    if (tls_0.state.first[pool])
        State()->last[pool]->next = node;
    else
        State()->first[pool] = node;
    State()->last[pool] = node;
}

template <int Site>
static __forceinline unsigned char TestBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV *word = bv->head;
    while (word && word->firstBit < base)
        word = word->next;
    if (!word || word->firstBit != base)
        return false;
    return (word->bits & BIT_masks[index & 63]) != 0;
}

// The original has the allocator and the release of a word in line at some sites and as calls at others.
enum PoolUse { InLine, AsCall };

template <int Site, PoolUse Pool>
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
        word = Pool == AsCall ? SbvAlloc(bv) : AllocateWord<Site>(bv);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

template <int Site, PoolUse Pool>
static __forceinline void ClearBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV *word = bv->head;
    while (word && word->firstBit < base)
        word = word->next;
    if (word && word->firstBit == base) {
        word->bits &= BIT_clear_masks[index & 63];
        if (!word->bits) {
            if (Pool == AsCall)
                SbvFreeNode(bv, word);
            else
                FreeWord(bv, word);
        }
    }
}

// ---- operands ----

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline int registerKindMask(unsigned kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int leafKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
// Called with the kind as a signed char where a leafKindMask of the same kind stands before it: the two shifts stay
// separate that way.
static __forceinline int memRefKindMask(int kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *makeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg)
{
    Tuple *p = tls_0.state.freeRegs;
    if (p) {
        tls_0.state.freeRegs = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    RegTuple *t = ::new(p) RegTuple;
    t->opcode = op;
    t->type = type;
    t->sym = sym;
    t->reg = reg;
    return (Tuple *)t;
}

static __forceinline Tuple *replaceDst(Tuple *t, Tuple *old, Tuple *replacement)
{
    Tuple *leaf = Tuple::UseLeaf(replacement);
    leaf->next = old->next;
    old->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = leaf;
    else
        t->dst = leaf;
    old->next = 0;
    if (leafKindMask(old->kind))
        old->operandFlags &= ~0x40;
    if (memRefKindMask((signed char)old->kind))
        Tuple::UnlinkMemRefRegs(t, old);
    if (memRefKindMask(leaf->kind) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple(t);
    Tuple::Free(old);
    return leaf;
}

static __forceinline void replaceMemRefReg(Tuple *t, Tuple *from, Tuple *to)
{
    Tuple *parent;
    Tuple *ref = Tuple::FindMemRef(t, from, &parent);
    if (ref->src == from)
        ref->src = to;
    else
        ref->dst = to;
    from->operandFlags &= ~0x80;
    to->operandFlags |= 0x80;
}

static __forceinline Tuple *replaceSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    int gcPtr = 0;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & TUPLE_GC_POINTER))
        gcPtr = 1;
    if (leafKindMask(leaf->kind))
        leaf = Tuple::UseLeaf(leaf);
    leaf->next = old->next;
    old->next = leaf;
    unsigned char kind = old->kind;
    if (leafKindMask(kind) && (old->operandFlags & 0x80))
        replaceMemRefReg(t, old, leaf);

    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        t->src = old->next;
    old->next = 0;
    if (leafKindMask(old->kind))
        old->operandFlags &= ~0x40;
    if (memRefKindMask((signed char)old->kind))
        Tuple::UnlinkMemRefRegs(t, old);
    if (leafKindMask(leaf->kind) && memRefKindMask((signed char)leaf->kind) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (gcPtr)
        leaf->set_isGcPtrRef(1);
    Tuple::Free(old);
    return leaf;
}

// ---- symbols ----

// The barrier in this step and the next keeps the answer a value that the caller tests, as in the original; without it
// c2 branches straight from the load or the search.
static __forceinline unsigned char liveFlag(tagSYM *sym)
{
    unsigned char result = sym->live;
    _ReadWriteBarrier();
    return result;
}

template <int Site>
static __forceinline unsigned char testBitValue(tagBV *bv, unsigned index)
{
    unsigned char result = TestBit<Site>(bv, index);
    _ReadWriteBarrier();
    return result;
}

template <int Site>
static __forceinline unsigned char isLive(tagSYM *sym, tagBV *live)
{
    if (sym->definition)
        return sym->live;
    return TestBit<Site>(live, sym->index);
}

static __forceinline bool contains(tagSYM *sym, tagSYM *part)
{
    if (sym->offset > part->offset)
        return false;
    return sym->offset + sym->size >= part->offset + part->size;
}

static __forceinline bool overlaps(tagSYM *sym, tagSYM *other)
{
    return other->offset < sym->offset + sym->size && sym->offset < other->offset + other->size;
}

// A definition: nothing inside the symbol is live before it.
template <int Site, PoolUse Pool>
static __forceinline void killParts(tagSYM *sym, tagBV *live, tagBV *kill)
{
    if (!sym->definition) {
        for (tagSYM *s = sym->base; s; s = s->next) {
            if (contains(sym, s)) {
                unsigned index = s->index;
                ClearBit<Site, Pool>(live, index);
                SetBit<Site, AsCall>(kill, index);
            }
        }
    } else {
        for (tagSYM *s = sym->base; s; s = s->next)
            if (contains(sym, s))
                s->live = 0, s->used = 1;
    }
}

// 0x4000 marks the last use of a value.
static __forceinline void clearLastUse(Tuple *leaf)
{
    leaf->operandFlags &= ~0x4000;
}

static __forceinline void markIfDead(Tuple *leaf, tagSYM *sym, tagBV *live)
{
    if (!isLive<3>(sym, live)) {
        if (!State()->field_dd7c)
            leaf->operandFlags |= 0x4000;
    }
}

// The one later use that the value of the destination can be moved to, by the symbol it is known under there.
static __forceinline tagSYM *findCandidate(tagSYM *sym, tagBV *live, tagBV *avail)
{
    tagSYM *found = 0;
    for (tagSYM *s = sym->base; s; s = s->next) {
        unsigned index = s->index;
        if (TestBit<1>(live, index)) {
            if (found || !TestBit<2>(avail, index) || !s->candidate)
                return 0;
            found = s;
        }
    }
    return found;
}

// Can `from` be moved down to right before `to`?
static __forceinline bool movable(Tuple *from, Tuple *to)
{
    Tuple *last = to->prev;
    return (unsigned char)ItfMovableInRange(from->next, last, from) != 0;
}

// @ 0x100dbb80 forced 0,1,2,3,4,5,6,7,8,9,177,178,179,180,181,182,183,184,185,186,187,188,189,191,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,38,39,40,41,42,43,44,45,46,47,50,51,52,53,54,130,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,83,84,85,86,87,142,88,141~,89,90,92,93,94,48,49,61~,118,119,120,219,131,132,133,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,143,144,145,146,209,210,211,148,151,152,153,154,155,156,157,158,212,213,214,215,216,217,220,221,222,223,224,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,251,123,124,240,241,122,134,135,136,137,250,138,139,140,121,82~,95,96,194,195,196,197,205,206,198,199,200,207,208,235,237,201,202,233,234,218,203,204,55,56,57,58,114,115,116,59,60,247,248,267,244,245,246,117,236,36,37,91,242,225,226,227,228,229,125,126,127,128,129,238,239,149,150,230,231,232,249~,243,147,252,253/254,255,256,257,258,259,260,261,262,190,192,193,263,264,265,266,268,269,270,271,272,273; lines docs/forced/100dbb80.txt
void GdfInstrSdsu(Tuple *instr, tagBV *live, tagBV *kill, tagBV *avail, Tuple **)
{
    Tuple *dst = instr->dst;
    if (dst && registerKindMask(dst->kind)) {
        tagSYM *sym = dst->sym;
        if (sym->kind == 3 && !sym->definition && !(sym->field_b & 4)) {
            tagSYM *found = findCandidate(sym, live, avail);
            if (found && movable(instr, found->candidate) &&
                SduTypesCompatible(instr->type, found->type)) {
                Tuple *candidate = found->candidate;
                Tuple *use = found->use;
                markIfDead(dst, dst->sym, live);
                killParts<4, InLine>(dst->sym, live, kill);
                found->candidate = 0;
                found->use = 0;
                ClearBit<5, InLine>(avail, found->index);

                TupleType type = dst->type;
                tagSYM *reg = SymMakeTmpReg(type);
                Tuple *leaf = replaceDst(instr, dst, makeReg(0x4fb, type, reg, reg));
                leaf->sym->definition = instr;
                leaf->sym->live = 1;
                leaf->sym->flags |= 0x200;
                if (instr->flags & TUPLE_GC_POINTER)
                    leaf->sym->field_a |= 0x40;

                TupleType useType = use->type;
                leaf = replaceSrc(candidate, use, leaf);
                leaf->type = useType;
                if (useType.bits != leaf->sym->type.bits)
                    leaf->sym = SymMakeEquiv(leaf->sym, useType, useType.bits & 0xfff,
                                             found->offset - found->base->offset);
                leaf->operandFlags |= 0x4000;
            }
        }
        for (Tuple *t = instr->dst; t; t = t->next) {
            // Two tests, as in the original: `cmp eax, 1`, then `sub eax, 2`.
            int kind = t->kind;
            if (kind != 1) {
                switch (kind) {
                case 2: break;
                default: continue;
                }
            }
            {
                clearLastUse(t);
                markIfDead(t, t->sym, live);
                killParts<7, AsCall>(t->sym, live, kill);
                tagSYM *killed = t->sym;
                killed->candidate = 0;
                killed->use = 0;
            }
        }
    }

    for (Tuple *t = instr->src; t; t = t->next) {
        switch (t->kind) {
        case 1:
        case 2: {
            tagSYM *s = t->sym;
            t->operandFlags &= ~0x4000;
            SetBit<8, InLine>(avail, s->index);
            if (isLive<9>(s, live)) {
                s->candidate = 0;
                s->use = 0;
            } else {
                s->candidate = instr;
                s->use = t;
            }

            tagSYM *sym = t->sym;
            if (sym->definition) {
                if (!liveFlag(sym)) {
                    t->operandFlags |= 0x4000;
                    sym->live = 1;
                }
                for (tagSYM *p = sym->base; p; p = p->next)
                    if (p == sym || overlaps(sym, p))
                        p->used = 0;
            } else {
                if (!testBitValue<10>(live, sym->index)) {
                    t->operandFlags |= 0x4000;
                    SetBit<11, InLine>(live, sym->index);
                }
                for (tagSYM *p = sym->base; p; p = p->next) {
                    unsigned index = p->index;
                    if (p == sym || overlaps(sym, p))
                        ClearBit<12, AsCall>(kill, index);
                    if (State()->checkSpecialOverlap && WvmIsMBSpecialOverlap(p, sym))
                        SbvSetBit(live, index);
                }
            }
            break;
        }
        case 6:
            GdfSetAliasSymsLive(t->memoryPas, live, kill);
            break;
        case 0xb:
            GdfSetAliasSymsLive(t->pas, live, kill);
            break;
        case 3: case 4: case 5: case 7: case 8: case 9:
            break;
        default:
            __assume(0);
        }
    }
}
