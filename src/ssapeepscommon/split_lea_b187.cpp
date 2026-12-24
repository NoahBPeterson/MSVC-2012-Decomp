// PpSsaSplitComplexLea (ssapeepscommon.obj): splits a `lea` with three parts, which is slow, into a `lea` and an `add`, or
// into cheaper forms.
// build: ltcg
class TupleType {
public:
    unsigned bits;                  // 0..11 the size in bytes, 12..16 the base type

    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
    char field_24[0x40];            // an entry of the register table is 0x64 bytes
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *link;                    // 0x18: the definition of a use
    unsigned scale : 4;             // 0x1c, of an address
    unsigned field_1c : 28;
    char field_20[8];
    tagSYM *reg;                    // 0x28
    union {
        int position;               // 0x2c, of an instruction
        tagSYM *addressSym;         // 0x2c, of an address
    };
    union {
        Tuple *src;                 // 0x30
        Tuple *base;                // 0x30, of an address
    };
    union {
        Tuple *dst;                 // 0x34
        Tuple *index;               // 0x34, of an address
    };
    int offset;                     // 0x38, of an address

    void set_ssa_DefNo(unsigned value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *PrependSrc(Tuple *t, Tuple *leaf);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *Copy(Tuple *leaf, int deep);
};

extern const unsigned long RegAttrib[];
struct ThreadState {
    char field_0[0x115a4];
    int splitLeas;                  // 0x115a4
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;              // 0x08
};
__declspec(thread) ThreadBlock tls_block;

unsigned long MapOpcode(unsigned long op);
unsigned SsaAddForwardEdge();
void SsaAddAllUses(Tuple *t);
void SsaRemoveAllUses(Tuple *t);
int PpCcLiveAtTuple(Tuple *t);
void PpAddCcDst(Tuple *t);
void PpSsaRetypeReg(Tuple *leaf, TupleType type);
Tuple *PpSsaAllocateTmpIntReg(Tuple *t);

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x20);
    return kind;
}

static __forceinline int IsRegister(Tuple *t)
{
    return Kind(t) == 1 && t->reg && *(volatile unsigned char *)&t->reg->kind == Kind(t);
}

static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << Kind(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// A register that the SSA form follows.
static __forceinline int IsSsaRegister(Tuple *t)
{
    if (!IsRegister(t))
        return 0;
    if (!KindIn(t, 6) && !KindIn(t, 0x60))
        return 0;
    if (IsRegister(t) && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}


static __forceinline int IsStackOrFrame(unsigned number)
{
    return number == 0xe || number == 6 || number == 0x1e || number == 0x16;
}

// Makes `t`, which defines a register, a definition of its own.
static __forceinline void Define(Tuple *t, Tuple *like)
{
    t->dst->set_ssa_DefNo(SsaAddForwardEdge());
    t->dst->link = t;
    t->position = like->position;
    SsaAddAllUses(t);
}

static __forceinline void SetUse(Tuple *&use, Tuple *&definition)
{
    use->field_14 &= ~3;
    use->set_ssa_DefNo(0);
    use->link = definition;
}

static __forceinline void MakeAdd(Tuple *t)
{
    t->opcode = MapOpcode(3);
    PpAddCcDst(t);
}

// @ 0x100e7920 open 93% regalloc: the statements and calls are the original's; t, dst and the parts of the address get other
// registers and slots, and the arms stand in another order. Tried: searches over the branch weights of a guessed profile; fit and
// a register search do not come near (109 instructions still differ at best), so doubt the source: the original reads t->src again several times
int PpSsaSplitComplexLea(Tuple *t, Tuple **out)
{
    ThreadState *state = &tls_block.state;
    if (!state->splitLeas)
        return 0;
    Tuple *dst = t->dst;
    Tuple *address = t->src;
    if (!IsSsaRegister(dst) || !dst->link)
        return 0;
    if (address->kind != 5)
        return 0;
    tagSYM *sym = address->addressSym;
    __int64 offset = address->offset;
    Tuple *base = address->base;
    Tuple *index = address->index;
    if (address->opcode != 0x500) {
        if (!base || base->kind != 1 || !base->reg || base->reg->kind != 1 || base->reg->number == 5)
            return 0;
        if (!index)
            return 0;
        if (offset == 0 && !sym) {
            unsigned baseNumber = base->reg->number;
            unsigned scale = address->scale;
            if (!IsStackOrFrame(baseNumber))
                return 0;
            unsigned indexNumber = index->reg->number;
            if (scale == 0 && indexNumber != 0x16 && indexNumber != 6 && indexNumber != 0xe && indexNumber != 0x1e) {
                address->base = index;
                address->index = base;
                *out = t;
                return 1;
            }
            if (baseNumber == indexNumber && scale == 0) {
                SsaRemoveAllUses(t);
                Tuple *doubled = Tuple::MakeEa(0x501, address->type, 0, 0, 0, index);
                doubled->scale = 1;
                Tuple::ReplaceSrc(t, address, doubled);
            } else {
                if (PpCcLiveAtTuple(t))
                    return 0;
                if (((unsigned short)base->type.bits ^ (unsigned short)dst->type.bits) & 0xfff)
                    return 0;
                unsigned number = dst->reg->number;
                Tuple *first;
                if (scale != 0) {
                    if (number == baseNumber)
                        return 0;
                    SsaRemoveAllUses(t);
                    MakeAdd(t);
                    Tuple *scaled = Tuple::MakeEa(0x501, t->type, 0, 0, 0, index);
                    scaled->scale = address->scale;
                    first = Tuple::MakeUnary(0x114, t->type, dst, scaled, Tuple::InsertBefore, t);
                    Define(first, t);
                    Tuple::PrependSrc(t, dst);
                    Tuple::ReplaceSrc(t, address, base);
                    SetUse(t->src, first->dst);
                } else {
                    SsaRemoveAllUses(t);
                    MakeAdd(t);
                    if (number == baseNumber) {
                        Tuple::PrependSrc(t, base);
                        Tuple::ReplaceSrc(t, address, index);
                    } else if (number == indexNumber) {
                        Tuple::PrependSrc(t, index);
                        Tuple::ReplaceSrc(t, address, base);
                    } else {
                        first = Tuple::MakeUnary(0x13b, t->type, dst, base, Tuple::InsertBefore, t);
                        Define(first, t);
                        Tuple::PrependSrc(t, dst);
                        Tuple::ReplaceSrc(t, address, index);
                        t->src->set_ssa_DefNo(0);
                        SetUse(t->src, first->dst);
                    }
                }
            }
        } else if (index->kind == 1 && index->reg && index->reg->kind == 1 && base->reg->number == index->reg->number &&
                   address->scale == 0) {
            SsaRemoveAllUses(t);
            Tuple *doubled = Tuple::MakeEa(0x501, address->type, sym, (long)offset, 0, index);
            doubled->scale = 1;
            Tuple::ReplaceSrc(t, address, doubled);
        } else {
            TupleType type = t->type;
            Tuple *sum = Tuple::MakeUnary(0x114, type, dst, address, Tuple::InsertBefore, t);
            sum->src->offset = 0;
            sum->src->addressSym = 0;
            Define(sum, t);
            SsaRemoveAllUses(t);
            if (!sym && !PpCcLiveAtTuple(t)) {
                MakeAdd(t);
                Tuple::ReplaceSrc(t, address, sum->dst);
                SetUse(t->src, sum->dst);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(type, offset));
            } else {
                Tuple *rest = Tuple::MakeEa(0x4fe, type, sym, (long)offset, sum->dst, 0);
                Tuple::ReplaceSrc(t, address, rest);
                SetUse(rest->src, sum->dst);
            }
        }
    } else {
        TupleType type = t->type;
        if (index->kind != 1 || !index->reg || index->reg->kind != 1)
            return 0;
        if (offset != 0)
            return 0;
        if (index->reg->base->number == dst->reg->base->number) {
            dst = PpSsaAllocateTmpIntReg(t);
            if (!dst)
                return 0;
            PpSsaRetypeReg(dst, type);
        }
        Tuple *data = Tuple::MakeUnary(0x114, type, dst, Tuple::MakeDataAddr(0x4fc, sym), Tuple::InsertBefore, t);
        unsigned number = SsaAddForwardEdge();
        data->dst->field_14 = data->dst->field_14 & ~1 | 2;
        data->dst->set_ssa_DefNo(number);
        data->dst->link = data;
        data->position = t->position;
        SsaAddAllUses(data);
        SsaRemoveAllUses(t);
        if (address->scale == 0 && !PpCcLiveAtTuple(t)) {
            if (index->reg->base->number == t->dst->reg->base->number) {
                MakeAdd(t);
                Tuple::ReplaceSrc(t, address, index);
                PpSsaRetypeReg(t->src, type);
                Tuple::AppendSrc(t, data->dst);
                SetUse(t->src->next, data->dst);
            } else {
                MakeAdd(t);
                Tuple *copy = Tuple::Copy(index, 0);
                Tuple::ReplaceSrc(t, address, data->dst);
                SetUse(t->src, data->dst);
                Tuple::AppendSrc(t, copy);
                PpSsaRetypeReg(t->src->next, type);
            }
        } else {
            Tuple *sum = Tuple::MakeEa(0x4ff, type, 0, 0, data->dst, index);
            sum->scale = address->scale;
            Tuple::ReplaceSrc(t, address, sum);
            SetUse(sum->src, data->dst);
        }
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
