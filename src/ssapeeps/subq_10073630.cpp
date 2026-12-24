// build: ltcg
// A load `mov r, [m]`: take the register of an earlier load or store of the same place instead, or give r to a later
// instruction that reads the place.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;        // of a register
    int field_24;
    int offset;             // in the root symbol
};

enum TyBaseType { TYBASE_FLOAT = 5 };
enum tagMEMPOOL { POOL_0 = 0 };
enum TyFEAlign { ALIGN_0 };

class TupleType {
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size);
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;     // the 16-byte vector types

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
    unsigned flags;
    int field_20;
    int field_24;
    tagSYM *reg;
    tagSYM *sym;            // of a memory operand
    union { Tuple *src; Tuple *base; };
    union { Tuple *dst; Tuple *index; };
    int offset;

    unsigned char get_kind();
    Tuple *get_src();
    void set_ssa_DefNo(unsigned number);
    TupleType &get_tupleType();
    unsigned short get_tupleTypeSize();
    TyBaseType get_tupleTypeBaseType();
    static Tuple *Copy(Tuple *, tagMEMPOOL pool);
};

struct SSAUSE {
    Tuple **link;           // where the instruction holds the use
    Tuple *instr;
};

struct SSAUSEVEC {
    unsigned count;
    int field_4;
    SSAUSE *uses;
};

extern const unsigned long RegAttrib[];
struct ThreadState {
    char field_0[0x114cc];
    SSAUSEVEC *uses;
};
__declspec(thread) ThreadState tls_0;

int PpSsaIndir1Covers2(Tuple *, Tuple *);
int MscCanReplaceMemWithReg(Tuple *, Tuple *, tagSYM *, int);
int MscCanResizeRegisterToSize(tagSYM *, unsigned);
int PpSsaTupDominatesIndir(Tuple *, Tuple *, unsigned long, Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
int PpDstUse(Tuple *, Tuple *);
int PpSsaIndir1Compatible2(Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// The accessors stay calls; the link sees that they keep ecx.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) TupleType &Tuple::get_tupleType() { return type; }
__declspec(noinline) unsigned short Tuple::get_tupleTypeSize() { return type.bits & 0xfff; }
__declspec(noinline) TyBaseType Tuple::get_tupleTypeBaseType() { return (TyBaseType)(type.bits & 0x1f000); }

__declspec(noinline) Tuple *Tuple::get_src() { return src; }
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned number) { field_14 = (number << 2) | (field_14 & 3); }
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
    _ReadWriteBarrier();                    // the call stays although nobody uses the type
}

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

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

static __forceinline int IsFloat(const TupleType &type)
{
    unsigned bits = type.bits;
    __assume(&type != 0);
    return (bits & 0x1f000) == 0x5000;
}

static __forceinline unsigned short SizeOf(const TupleType &type) { return (unsigned short)type.bits & 0xfff; }

static __forceinline unsigned ByteSize(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }

static __forceinline int IsVector(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    return type.BaseType() == 12 && type.Size() <= 16 || type.BaseType() == 13 && type.Size() <= 16 || type.BaseType() == 14 && type.Size() <= 16;
}

// The same with the comparisons in place, as the original has it for the load.
static __forceinline int IsVectorInline(const TupleType &type, unsigned bits)
{
    if (bits == g_103e7370.bits || bits == g_103e736c.bits || bits == g_103e7368.bits)
        return 1;
    unsigned base = (bits >> 12) & 0x1f;
    return base == 12 && SizeOf(type) <= 16 || base == 13 && SizeOf(type) <= 16 || base == 14 && SizeOf(type) <= 16;
}

// The same for a type whose base type is at hand.
static __forceinline int IsVectorOf(const TupleType &type, unsigned base)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    return base == 12 && SizeOf(type) <= 16 || base == 13 && SizeOf(type) <= 16 || base == 14 && SizeOf(type) <= 16;
}

// Whether two memory operands name the same place, apart from their registers.
static __forceinline int SameAddress(Tuple *a, Tuple *b)
{
    if (!(a->sym && b->sym && a->sym->root == b->sym->root || !a->sym && !b->sym))
        return 0;
    int first = a->sym ? a->sym->offset : 0;
    int second = b->sym ? b->sym->offset : 0;
    int secondOffset = b->offset;
    int firstOffset = a->offset;
    if (firstOffset + first != second + secondOffset)
        return 0;
    return 1;
}

// Whether the first memory operand holds all of the second.
static __forceinline int Covers(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 0;
    int first = a->offset + (a->sym ? a->sym->offset : 0);
    int second = b->offset + (b->sym ? b->sym->offset : 0);
    if (first > second)
        return 0;
    return first + (int)ByteSize(a) >= second + (int)ByteSize(b);
}

static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }

// MscIsTupCopy, in place.
static __forceinline int IsCopy(Tuple *t)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!IsVector(TypeOf(t->src)) || !IsVector(TypeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (SizeOf(TypeOf(t)) < 16)
            return 1;
        break;
    }
    return 0;
}


// Kind 6 only, after a test for either kind of memory.
static __forceinline int IsIndirectStore(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (kind != 2 && kind != 6)
        return 0;
    _ReadWriteBarrier();
    if (kind != 6)
        return 0;
    return 1;
}

// Whether the leaf is a memory operand of kind 6 that holds all of mem.
static __forceinline int HoldsAll(Tuple *leaf, Tuple *mem)
{
    unsigned char kind = leaf->kind;
    if (kind != 6 && kind != 2)
        return 0;
    _ReadWriteBarrier();                    // two tests of the kind, one after the other
    if (kind != 6)
        return 0;
    return Covers(leaf, mem);
}

// @ 0x10073630 open 90% regalloc: whole body. The original is made for size although it has a profile: with the measured counts, `speed off`, `frame align pad` and `conv PpSsaTupDominatesIndir dead=2`, 8 minutes of search over registers and priorities halve the difference and leave about 180 lines: registers, stack slots, block order. Not explained: the symbol of a leaf is compared in memory (cmp [edx+2ch], 0) in the first two uses of SameAddress but not in the third, and the size word of the store stays in a register across the calls (a local gives that, but the rest gets worse; so does EquivType in the file)
int PpSsaIndirLoad(Tuple *t, Tuple **out)
{
    Tuple *mem = t->src;
    if (mem->flags & 0x100)
        return 0;
    Tuple *base = mem->base;
    Tuple *index = mem->index;
    Tuple *leaf = 0;
    if (base && SsaDef(base))
        leaf = base;
    // The register with fewer uses gives the shorter list to look through.
    if (index && SsaDef(index)
        && (!leaf || State()->uses[leaf->field_14 >> 2].count > State()->uses[index->field_14 >> 2].count))
        leaf = index;
    if (!leaf)
        return 0;

    unsigned number = leaf->ud_link->field_14 >> 2;
    if (State()->uses[number].count > 0x40)
        return 0;
    unsigned size = ByteSize(t);
    if (State()->uses[number].count > 0x100)
        return 0;
    for (unsigned i = 0; i < State()->uses[number].count; ++i) {
        Tuple **link = State()->uses[number].uses[i].link;
        Tuple *use = State()->uses[number].uses[i].instr;

        // An earlier load of the place: use its register.
        if (IsCopy(use) && KindOf(use->dst) == 1 && HoldsAll(use->src, mem) && SameAddress(use->src, mem) && !(use->src->flags & 0x100)
            && ByteSize(use) <= size && use != t) {
            unsigned bits = use->type.bits;
            int isVector = IsVectorInline(use->type, bits);
            const TupleType &loadType = t->get_tupleType();
            if (isVector == IsVector(loadType) && MscCanReplaceMemWithReg(t, t->src, 0, 1)
                && ((bits & 0x1f000) == 0x5000) == IsFloat(loadType)) {
                Tuple *loaded = use->dst;
                if (loaded->reg->offset == 0
                    && PpSsaTupDominatesIndir(use, t, 0, mem) && !PpDstUse(t->src, t)
                    && PpCanPropagateForward(loaded, use, t) && PpCanPropagateForward(use->src, use, t)) {
                    unsigned copies = use->dst->field_14 >> 2;
                    if (State()->uses[copies].count == 0)
                        continue;
                    Tuple **copy = State()->uses[copies].uses[0].link;
                    Tuple *dst = t->dst;
                    TupleType((TyBaseType)dst->type.BaseType(), SizeOf(dst->type), ALIGN_0);
                    if (!MscCanResizeRegisterToSize((*copy)->reg, ByteSize(dst)))
                        continue;
                    PpSsaTupReplaceSrc(t, t->src, Tuple::Copy(*copy, POOL_0));
                    *out = t;
                    return 1;
                }
            }
        }

        // An earlier store to the place: use the register it stored.
        if (IsCopy(use) && use->src->kind == 1) {
            Tuple *store = use->dst;
            if (IsIndirectStore(store) && link != &use->src && ByteSize(use) <= size) {
                Tuple *load = t->src;
                if (MscCanResizeRegisterToSize(use->src->reg, ByteSize(load)) && SameAddress(store, mem)
                    && IsFloat(store->type) == IsFloat(mem->get_tupleType()) && !(use->src->flags & 0x100)) {
                    const TupleType &type = use->type;
                    int isVector = IsVector(type);
                    const TupleType &loadType = t->get_tupleType();
                    if (isVector == IsVector(loadType) && use->src->reg->offset == 0
                        && MscCanReplaceMemWithReg(t, load, 0, 1) && PpSsaIndir1Covers2(store, load)
                        && PpSsaTupDominatesIndir(use, t, 0, mem) && !PpDstUse(t->src, t)
                        && PpCanPropagateForward(use->src, use, t) && PpCanPropagateForward(use->dst, use, t)) {
                        if (IsFloat(use->type) != IsFloat(loadType))
                            continue;
                        // Built and not used; the original calls the constructor too.
                        TupleType(t->get_tupleTypeBaseType(), t->get_src()->get_tupleTypeSize());
                        PpSsaTupReplaceSrc(t, t->src, Tuple::Copy(use->src, POOL_0));
                        *out = t;
                        return 1;
                    }
                }
            }
        }

        // A later instruction that reads the place: let it read the loaded register.
        if (use == t)
            continue;
        for (Tuple *load = use->src; load; load = load->next) {
            if (load->kind != 6 || (load->flags & 0x100))
                continue;
            if (use->get_kind() != 0xc || ByteSize(use) > size)
                continue;
            Tuple *dst = t->dst;
            if (!MscCanResizeRegisterToSize(dst->reg, ByteSize(load)) || dst->get_kind() != 1)
                continue;
            const TupleType &type = use->get_tupleType();
            unsigned base = type.BaseType();
            int isFloat = base == TYBASE_FLOAT;
            const TupleType &loadType = t->get_tupleType();
            unsigned loadBase = loadType.BaseType();
            if (isFloat != (loadBase == TYBASE_FLOAT))
                continue;
            if (!MscCanReplaceMemWithReg(use, load, dst->reg, 1) || !SameAddress(load, mem))
                continue;
            if (IsVectorOf(type, base) != IsVectorOf(loadType, loadBase))
                continue;
            if (!PpSsaIndir1Covers2(t->src, load) || PpDstUse(t->src, t)
                || !PpSsaTupDominatesIndir(t, use, 0, mem)
                || !PpCanPropagateForward(t->src, t, use)
                || !PpCanPropagateForward(t->dst, t, use))
                continue;
            TupleType(load->get_tupleTypeBaseType(), load->get_tupleTypeSize());
            Tuple *copy = Tuple::Copy(t->dst, POOL_0);
            copy->field_14 &= ~3;
            copy->set_ssa_DefNo(0);
            copy->ud_link = t->dst;
            PpSsaTupReplaceSrc(use, load, copy);
            *out = t;
            return 1;
        }
    }
    return 0;
}
