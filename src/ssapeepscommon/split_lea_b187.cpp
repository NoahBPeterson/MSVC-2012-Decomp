// PpSsaSplitComplexLea (ssapeepscommon.obj): splits a `lea` with three parts, which is slow, into a `lea` and an `add`, or
// into cheaper forms.
// build: ltcg /O2
class TupleType {
public:
    unsigned bits;                  // 0..11 the size in bytes, 12..16 the base type

    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { POOL_DEFAULT };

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
    static Tuple *Copy(Tuple *leaf, tagMEMPOOL pool);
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

static __forceinline tagSYM *Reg(Tuple *t)
{
    return t->reg;
}

static __forceinline unsigned Number(tagSYM *reg)
{
    const unsigned &number = reg->number;
    return number;
}

// `Site` numbers the uses of a test in IsSsaRegister: each copy has branch counts of its own.
template <int Site>
static __forceinline int IsRegister(Tuple *t)
{
    return Kind(t) == 1 && Reg(t) && Reg(t)->kind == Kind(t);
}

template <int Site>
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
    if (!IsRegister<0>(t))
        return 0;
    if (!KindIn<0>(t, 6) && !KindIn<1>(t, 0x60))
        return 0;
    if (IsRegister<1>(t) && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

static __forceinline tagSYM *RegOf(Tuple *leaf)
{
    tagSYM *reg = leaf->reg;
    __assume(reg != 0);
    return reg;
}

// Whether two registers are parts of one: the full register's number is the same.
static __forceinline int SameBase(tagSYM *a, tagSYM *b)
{
    tagSYM *base = b->base;
    __assume(base != 0);
    return a->base->number == base->number;
}

// Not 0 when an address has a symbol.
static __forceinline int HasSym(tagSYM *sym)
{
    if (!sym)
        return 0;
    return (int)sym;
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

// `definition` defines what the operand `use` reads.
static __forceinline void SetUse(Tuple *&use, Tuple *const &definition)
{
    use->field_14 &= ~3;
    use->set_ssa_DefNo(0);
    use->link = definition;
}

static __forceinline Tuple *NonNull(Tuple *const &t)
{
    Tuple *value = t;
    __assume(value != 0);
    return value;
}

// The same as SetUse; here the original reads `definition` before `use`.
static __forceinline void SetUseEarly(Tuple *&use, Tuple *const &definition)
{
    use->field_14 &= ~3;
    use->set_ssa_DefNo(0);
    use->link = NonNull(definition);
}

// The same as SetUse, for the second operand of `t`.
static __forceinline void SetSecondUse(Tuple *t, Tuple *const &definition)
{
    t->src->next->field_14 &= ~3;
    t->src->next->set_ssa_DefNo(0);
    t->src->next->link = definition;
}

static __forceinline void SetScale(Tuple *address, const unsigned &scale)
{
    __assume(scale < 16);
    address->scale = scale;
}

static __forceinline void MakeAdd(Tuple *t)
{
    t->opcode = MapOpcode(3);
    PpAddCcDst(t);
}

// @ 0x100e7920 forced 0,1,2,3,4,5,6,7,8,9,10,20,21,11,12,13,14,15,16,17,18,19,33,44,45,46,47,48,49,50,51,52,53,34,35,36,37,38,39,40,31,32,54,55,22,23,24,25,26,29,30,56,57,58,59,60,61,62,63,64,65,66,67,41,42,43,69,70,71,27,28,68,72,73,74/75,76,77,78; speed off; counts entry=30798 fill L3#1=29260/1540 L7#2=21789/1147 L9#1=15253/6536 L15#1=9152/6101 L17#1=305/5796 L17#2=290/5506 L17#3=5231/275 L19#1=4969/262 L21#1=1491/3478 L23#1=1342/149 L36#1=2892/1928 L58#1=458/8694 L58#2=435/8259 L58#3=413/7846 L58#4=392/7454 L58#5=7081/373 L60#1=6373/708 L62#1=3186/3187 L62#2=319/2868 L68#1=1023/1535 L68#2=460/1075 L68#3=269/806 L68#4=161/645 L68#5=97/548 L74#1=1407/603 L80#1=1429/159 L82#1=1286/143 L86#1=514/772 L87#1=695/77 L102#1=514/0 L105#1=514/0 L119#1=350/3155 L119#2=315/2840 L119#3=284/2556 L119#4=1789/767 L119#5=230/537 L131#1=1187/1781 L131#2=356/1425; prio _offset$1 93; reg s1826#2 eax; copyprop L62#13 off; reg t1528 ecx; reg t1529 edx; reg t1544 ecx; reg t1549 ecx; reg t1523 ecx; slot _baseNumber$1 -28; order 31 11 < 10; corder _offset$2$3843 < _scale$1 < _offset$1$3842 < _base$1 < _out$1; lines docs/forced/100e7920.txt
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
    if (address->opcode == 0x500) {
        TupleType type = t->type;
        if (index->kind != 1 || !index->reg || index->reg->kind != 1)
            return 0;
        if (offset != 0)
            return 0;
        if (SameBase(RegOf(index), dst->reg)) {
            dst = PpSsaAllocateTmpIntReg(t);
            if (!dst)
                return 0;
            PpSsaRetypeReg(dst, type);
        }
        Tuple *symbol = Tuple::MakeDataAddr(0x4fc, sym);
        Tuple *data = Tuple::MakeUnary(0x114, type, dst, symbol, Tuple::InsertBefore, t);
        unsigned number = SsaAddForwardEdge();
        data->dst->field_14 = data->dst->field_14 & ~1 | 2;
        data->dst->set_ssa_DefNo(number);
        data->dst->link = data;
        data->position = t->position;
        SsaAddAllUses(data);
        SsaRemoveAllUses(t);
        if (address->scale == 0 && !PpCcLiveAtTuple(t)) {
            if (SameBase(RegOf(index), t->dst->reg)) {
                MakeAdd(t);
                Tuple::ReplaceSrc(t, address, index);
                PpSsaRetypeReg(t->src, type);
                Tuple::AppendSrc(t, data->dst);
                SetSecondUse(t, data->dst);
            } else {
                MakeAdd(t);
                Tuple *copy = Tuple::Copy(index, POOL_DEFAULT);
                Tuple::ReplaceSrc(t, address, data->dst);
                SetUseEarly(t->src, data->dst);
                Tuple::AppendSrc(t, copy);
                PpSsaRetypeReg(t->src->next, type);
            }
        } else {
            Tuple *sum = Tuple::MakeEa(0x4ff, type, 0, 0, data->dst, index);
            SetScale(sum, address->scale);
            Tuple::ReplaceSrc(t, address, sum);
            SetUse(sum->src, data->dst);
        }
    } else {
        if (!base || base->kind != 1 || !base->reg || base->reg->kind != 1 || base->reg->number == 5)
            return 0;
        if (!index)
            return 0;
        if (offset == 0 && !HasSym(sym)) {
            unsigned baseNumber = Number(base->reg);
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
                    TupleType type = t->type;
                    Tuple *scaled = Tuple::MakeEa(0x501, type, 0, 0, 0, index);
                    SetScale(scaled, address->scale);
                    first = Tuple::MakeUnary(0x114, type, dst, scaled, Tuple::InsertBefore, t);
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
        } else if (index->kind == 1 && index->reg && index->reg->kind == 1 && Number(base->reg) == Number(index->reg) &&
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
                SetUseEarly(t->src, sum->dst);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(type, offset));
            } else {
                Tuple *rest = Tuple::MakeEa(0x4fe, type, sym, (long)offset, sum->dst, 0);
                Tuple::ReplaceSrc(t, address, rest);
                SetUseEarly(rest->src, sum->dst);
            }
        }
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
