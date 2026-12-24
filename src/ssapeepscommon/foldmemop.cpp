// Fold an arithmetic instruction into the store of its result: `load r, [m]; op r, x; store [m], r` becomes `op [m], x`.
struct tagSYM;

class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned size : 12; unsigned rest : 20; };
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned field_14;
    Tuple *ud_link;
    int field_1c;
    int field_20;
    int field_24;
    union { tagSYM *reg; int value; };
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static void SwapSrcs(Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    unsigned number;        // of a register
    int field_24;
    int offset;             // in bits, of a register in the full one
};

struct SSAUSEVEC {
    int count;
    int field_4;
    void *uses;
};

struct ThreadState {
    char field_8[0x114c4];
    SSAUSEVEC *uses;
};
extern __declspec(thread) ThreadState tls_8;

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];

void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
Tuple *ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int PpCanPropagateBackward(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *(*)(Tuple *, Tuple *, Tuple *));
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYM *RegGetSubRegIfCan(tagSYM *, int, int);
void PpSsaTupReplaceDst(Tuple *, Tuple *);

static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline tagSYM *RegOf(Tuple *leaf) { tagSYM *v = leaf->reg; __assume(leaf != 0); return v; }
static __forceinline int IsPhysReg(Tuple *leaf)
{
    if (KindOf(leaf) != 1)
        return 0;
    tagSYM *reg = RegOf(leaf);
    return reg && reg->kind == 1;
}

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!KindIn(KindOf(leaf), 6) && !KindIn(KindOf(leaf), 0x60))
        return 0;
    if (IsPhysReg(leaf) && (RegAttrib[RegOf(leaf)->number] & 4))
        return 0;
    return leaf->ud_link;
}

static __forceinline int UseCount(Tuple *def)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->uses[(unsigned)def->field_14 >> 2].count;
}

static __forceinline unsigned short SizeOf(Tuple *t) { __assume(t != 0); return (unsigned short)t->type.bits & 0xfff; }

static __forceinline int ByteSize(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }
static __forceinline void SetSize(Tuple *t, unsigned short size) { __assume(size < 0x1000); t->type.size = size; }
static __forceinline Tuple *NextLink(Tuple *t) { Tuple **link = &t->next; __assume(link != 0); return *link; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *Next(Tuple *t) { __assume(t != 0); return t->next; }

namespace PpSsaFoldMemOpEqNS {

// noalias is a guess at what the whole-program link knows of them; without it the frame has a slot too many.
__declspec(noalias) bool MatchPattern1(Tuple *op, Tuple *store, Tuple *&load);
__declspec(noalias) bool MatchPattern2(Tuple *op, Tuple *store, Tuple *&load);
bool MatchPattern3(Tuple *op, Tuple *store);

// @ 0x10185610 forced 0,1,8,9,10,15,16,2,3,11,12,13,14,17,4,5,18,19,20,34,35,36,45,46,21,22,23,37,38,24,25,26,39,40,41,27,28,29,30,31,32,33,42,43,44,70,71,47,48,78,50,51,52,53,54,55,56,58,59,60,72,61,62,73,64,65,79,80,66,67,97,57,74,63,49/6,7,81,82,91,92,93,68,69,83,84,85,94,95,96,75,76,77,89,90,86,87,88; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?PpCanPropagateBackward@@YIHPAVTuple@@000P6IPAV1@000@Z@Z dead=4; reg _other$1 ecx; reg _type$1 edi; reg _second$1 ecx; reg s1229 edx; cse L2#2 off; cse L2#5 off; order 31 6 < 8; counts entry=1000000 total=1000 fill L35#1=1/0
bool PpSsaFoldMemOpEq(Tuple *store, Tuple **out)
{
    if (!SsaDef(store->src))
        return false;
    if (Tuple::QuerySideEffectHelper(store, 1))
        return false;
    if (store->dst->opcode == 0x504)
        return false;
    Tuple *def = store->src->ud_link;
    Tuple *op = def->ud_link;
    unsigned opcode = op->opcode;
    if (!opcode || opcode >= 0x4f5)
        return false;
    int offset = 0;
    if (!(Opcode_dope[opcode] & 0x40))
        return false;
    if (UseCount(def) != 1)
        return false;
    if (opcode <= 0xf7) {
        if (opcode != 0xf7 && opcode != 3 && opcode != 0x75 && opcode != 0xa)
            return false;
    } else {
        if (opcode < 0x16c)
            return false;
        if (opcode != 0x29e && opcode != 0x2b5 && opcode > 0x16d)
            return false;
    }

    Tuple *load = 0;
    bool swap = false;
    if (!MatchPattern1(op, store, load)) {
        if (!MatchPattern2(op, store, load) && !MatchPattern3(op, store))
            return false;
        swap = true;
    }
    if (swap & !(Opcode_dope[op->opcode] & 0x1000))
        return false;
    if (op->field_2c != store->field_2c)
        return false;
    if (!PpCanPropagateBackward(store->dst, store, op, op->next, ItfUseOrDefInRange))
        return false;
    Tuple *source = load;
    if (source) {
        if (!PpCanPropagateForward(source->src, source, op))
            return false;
        if (source->src->opcode == 0x504)
            return false;
    }

    // The operand that stays has to exist in the width of the memory.
    if (SizeOf(op) > SizeOf(store->dst)) {
        Tuple *other = swap ? SrcOf(op) : Next(SrcOf(op));
        if (other && other->kind == 1) {
            tagSYM *reg = other->reg;
            if (reg && reg->kind == 1 && !RegGetSubRegIfCan(reg, ByteSize(store->dst) * 8, reg->offset))
                return false;
        }
    } else if (SizeOf(op) < SizeOf(store->dst)) {
        if (op->opcode != 0xa || swap || SizeOf(op) != 4)
            return false;
        if (KindOf(Next(op->src)) != 7 || Next(op->src)->value < 0)
            return false;
    }

    Tuple *mem = source ? source->src : 0;
    SsaRemoveAllUses(op);
    SsaRemoveAllUses(store);
    if (source)
        SsaRemoveAllUses(source);
    if (swap)
        Tuple::SwapSrcs(op);
    if (source) {
        Tuple::UnlinkSrc(source, mem);
        Tuple::ReplaceSrc(op, op->src, mem);
        Tuple::Remove(source, 0);
    }
    if (SsaDef(store->dst))
        PpSsaTupReplaceDst(op, store->dst);
    else
        Tuple::ReplaceDst(op, op->dst, store->dst);
    Tuple::Remove(store, 0);
    if (SizeOf(op->dst) != SizeOf(op)) {
        SetSize(op, SizeOf(op->dst));
        TupleType type = op->type;
        if (Next(op->src)) {
            Tuple *second = Next(op->src);
            if (second->kind == 1 && second->reg && second->reg->kind == 1)
                offset = second->reg->offset / 8;
            SzoRetypeLeaf(NextLink(op->src), type, offset);
        }
    }
    SsaAddAllUses(op);
    *out = op->ud_link;
    return true;
}

}
