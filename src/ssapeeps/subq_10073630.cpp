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
    __forceinline TupleType(const TupleType &like, unsigned short size, TyFEAlign align) { Init((TyBaseType)like.BaseType(), size, align); }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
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
__declspec(noinline) TyBaseType Tuple::get_tupleTypeBaseType() { return (TyBaseType)type.BaseType(); }

__declspec(noinline) Tuple *Tuple::get_src() { return src; }
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned number) { field_14 = (number << 2) | (field_14 & 3); }
__declspec(noinline) TupleType::TupleType(TyBaseType base, unsigned short size)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
    _ReadWriteBarrier();                    // the call stays although nobody uses the type
}
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
    _ReadWriteBarrier();                    // as above
}

// The body of src/misc/subq_10074bf0.cpp stands here too: PpSsaIndirLoad keeps edx over the call, because the link
// sees that this function writes only eax and ecx.
extern const long long Opcode_dope[];
__declspec(noinline) int MscCanReplaceMemWithReg(Tuple *t, Tuple *use, tagSYM *reg, int isReg)
{
    if (t->opcode == 0 || t->opcode >= 0x4f5)
        return 1;
    int result = 1;
    switch (t->opcode) {
    case 0x1e: case 0xe7: case 0xe8: case 0xe9: case 0xea: case 0x10d: case 0x10e: case 0x118: case 0x11a:
    case 0x145: case 0x146: case 0x148: case 0x149: case 0x14c: case 0x14d: case 0x14e: case 0x14f: case 0x150:
    case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc: case 0x226: case 0x227: case 0x228:
    case 0x229: case 0x22f: case 0x230: case 0x249: case 0x287: case 0x28e: case 0x2c2: case 0x2c3: case 0x2c5:
    case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2ea: case 0x2eb: case 0x2ec: case 0x317:
    case 0x31a: case 0x31b: case 0x31c: case 0x31d: case 0x32d: case 0x32e: case 0x32f: case 0x330: case 0x332:
    case 0x333: case 0x334: case 0x335: case 0x338: case 0x339: case 0x33a: case 0x33b: case 0x33f: case 0x343:
    case 0x3db: case 0x4c5: case 0x4c6: case 0x4c7: case 0x4c8: case 0x4c9: case 0x4cf: case 0x4d0: case 0x4d1:
    case 0x4d2: case 0x4e8: case 0x4ef:
        return 0;
    case 0x66: case 0x67: case 0x13e: case 0x1b2: case 0x1c8: case 0x247: case 0x250: case 0x251: case 0x252:
    case 0x254: case 0x255: case 0x256: case 0x2ff: case 0x300: case 0x310: case 0x328: case 0x375: case 0x376:
    case 0x377: case 0x379: case 0x381: case 0x382: case 0x383: case 0x384: case 0x415: case 0x416:
        if (isReg) {
            if (!reg || reg->root->number < 1 || reg->root->number > 0x10)
                return 0;
        }
        break;
    case 0x64: case 0x69: case 0x6e: case 0x6f: case 0x2fd: case 0x302: case 0x307: case 0x308:
        if (isReg) {
            if (!reg)
                return 0;
            unsigned number = reg->root->number;
            if (!(number >= 0x70 && number <= 0x7f) && !(number >= 0x90 && number <= 0x15f))
                return 0;
        }
        break;
    }
    if (isReg && (Opcode_dope[t->opcode] & 0x40)) {
        unsigned op = t->opcode;
        switch (op) {
        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b:
        case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
            return use != t->src->next->next;
        case 0x126: case 0x2b2: case 0x2b3:
            if (use == t->src || use == t->src->next)
                result = 0;
            return result;
        default:
            return use != t->src;
        }
    }
    return result;
}

// A caller with other arguments, as the original has in other files. With PpSsaIndirLoad as the only one, the link would
// put its constant arguments into the body above.
int PpSsaCanReplaceWithOwnReg(Tuple *t, Tuple *use, int isReg) { return MscCanReplaceMemWithReg(t, use, use->reg, isReg); }
// Another caller of set_ssa_DefNo, for the same reason.
void PpSsaNumberDef(Tuple *t, unsigned number) { t->dst->set_ssa_DefNo(number); }

static __forceinline Tuple *SrcOf(Tuple *t) { return t->src; }
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// These read a field into a variable of its own, so that the value takes a register while registers are given out, also
// where it is folded into a compare later. The hint is true: every caller has just used the leaf.
static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline unsigned FlagsOf(Tuple *leaf) { unsigned v = leaf->flags; __assume(leaf != 0); return v; }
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
    return (type.bits & 0x1f000) == 0x5000;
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

// The same with the size taken from the type word that is at hand.
static __forceinline int IsVectorSized(const TupleType &type, unsigned short word)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    return type.BaseType() == 12 && (word & 0xfff) <= 16 || type.BaseType() == 13 && (word & 0xfff) <= 16 || type.BaseType() == 14 && (word & 0xfff) <= 16;
}

// Ways to read the fields of an address: a direct read, one that is repeated at each use, and one with a variable.
static __forceinline tagSYM *SymOf(Tuple *t) { tagSYM *const &v = t->sym; __assume(t != 0); return v; }
static __forceinline tagSYM *SymIn(Tuple *t) { return t->sym; }
static __forceinline int OffsetOf(Tuple *t) { int v = t->offset; __assume(t != 0); return v; }

// Whether two memory operands name the same place, apart from their registers. Each of the three uses has its own
// copy, which differs only in how the fields and sums are held: one text for all three does not give the original's code.
static __forceinline int SameAddress1(Tuple *a, Tuple *b)
{
    if (!(SymOf(a) && SymIn(b) && SymOf(a)->root == SymIn(b)->root || !SymOf(a) && !SymIn(b)))
        return 0;
    int first = SymOf(a) ? SymOf(a)->offset : 0;
    int second = SymIn(b) ? SymIn(b)->offset : 0;
    int secondOffset = b->offset;
    int firstOffset = a->offset;
    if (first + firstOffset != second + secondOffset)
        return 0;
    return 1;
}

static __forceinline int SameAddress2(Tuple *a, Tuple *b)
{
    if (!(SymOf(a) && SymIn(b) && SymOf(a)->root == SymIn(b)->root || !SymOf(a) && !SymIn(b)))
        return 0;
    int first = SymOf(a) ? SymOf(a)->offset : 0;
    int second = SymIn(b) ? SymIn(b)->offset : 0;
    int secondOffset = b->offset;
    int firstOffset = a->offset;
    int secondPlace = second + secondOffset;
    if (first + firstOffset != secondPlace)
        return 0;
    return 1;
}

static __forceinline int SameAddress3(Tuple *a, Tuple *b)
{
    if (!(SymIn(a) && SymIn(b) && SymIn(a)->root == SymIn(b)->root || !SymIn(a) && !SymIn(b)))
        return 0;
    int first = SymIn(a) ? SymIn(a)->offset : 0;
    int second = SymIn(b) ? SymIn(b)->offset : 0;
    int secondOffset = OffsetOf(b);
    int firstOffset = OffsetOf(a);
    if (first + firstOffset != second + secondOffset)
        return 0;
    return 1;
}

// Whether the first memory operand holds all of the second.
static __forceinline int Covers(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 0;
    int first = a->offset + (SymIn(a) ? SymIn(a)->offset : 0);
    int second = b->offset + (SymIn(b) ? SymIn(b)->offset : 0);
    if (first > second)
        return 0;
    if (first + (int)ByteSize(a) < second + (int)ByteSize(b))
        return 0;
    return 1;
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

// @ 0x10073630 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,271,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,41,42,39,43,44,45,46,293,47,48,49,50,51,52,53,213,55,56,57,58,158,159,160,161,162,163,164,165,166,167,168,169,170,196,61,62,63,64,65,66,67,68,69,70,71,72,73,74,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,171,172,173,174,295,175,176,177,178,179,180,181,301,182,183,184,185,186,187,188,189,202,203,240,241,59,60,75,76,248,249,250,251,253,255,256,257,259,260,261,262,264,266,267,268,270~,272,273,274,275,277,279,280,281,283,284,285,286,288,290,291,292~,135,136,137,138,211,212,231,200,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,139,140,141,142,143,144,145,146,147,201,214,215,216,195~,148,149,229,230,207,208,209,210,150,151,152,153,154,190,191,192,204,205,206,155,156,157,197,198,199,193,194,300,243,294,242,219,220,298,299,302,303,223,224,227,228,217,218,221,222,225,226,304,305,258,269,282,54/244,245,246,247,252,254,263,265,40~,276,278,287,289,232,233,234,235,236,237,238,239,296,297; counts entry=1204900 fill L3#1=1200100/4800 L8#1=15700/1184400 L12#1=1155600/44500 L12#2=20/44480 L12#3=400/44080 L12#4=44060/20 L14#1=1184800/15300 L18#1=1173000/11800 L21#1=1172980/20 L23#1=1171560/7537600 L29#1=1467100/6070500 L29#2=1342600/4727900 L29#3=2542000/2185900 L29#4=400/2185500 L29#5=1600/2183900 L29#6=3000/2180900 L29#7=1173000/1007900 L34#1=20/1007880 L34#2=20/1007860 L34#4=20/1007840 L38#1=20/1007820 L38#2=878100/129720 L38#5=40560/60 L40#1=40/20 L57#1=1467100/6070440 L57#2=3769340/2301100 L62#2=418400/760000 L62#3=24200/735800 L65#1=4200/731600 L65#3=20/284680 L65#4=20/284660 L72#1=20/284640 L72#2=20/284620 L72#3=20/284600 L72#4=1400/283200 L72#5=276400/6800 L87#1=6364120/1173000 L89#1=6363120/13008800 L90#1=9531500/3477300 L90#2=5800/3471500 L92#1=1200/3470300 L92#2=3269900/200400 L95#1=18800/3251100 L95#2=3251080/20 L102#2=3251060/20 L104#1=99400/3151660 L104#2=1143000/2008660 L106#1=1142980/20 L111#1=74200/1068780 L111#2=21400/1047380 L111#3=873600/173780 L111#4=170200/3580; speed off; frame align pad; recalc _v$1 off; swap 478; prio _dst$1#2 106; prio _second$1#1 107; prio _first$1#1 131; prio _first$1#4 132; prio s3374 156; prio _out$1 162; prio _secondOffset$1#2 163; prio t2883 165; prio _type$1#1 166; prio _second$1#3 167; prio t2898 168; prio t2901 170; prio t2903 172; prio t2887 175; prio t2891 179; prio t2893 181; prio t2824 183; prio t2888 184; prio t2892 190; prio _firstOffset$1#2 196; prio t2877 200; prio _number$1 201; prio _stored$1 204; prio t2894 205; prio _v$1#6 225; prio _v$1#5 225; prio _v$1#7 228; reg t2873#1 ecx; reg s3429#1 ecx; reg t2818#1 esi; reg _first$1#2 esi; reg _second$1#3 ecx; reg _first$1#3 esi; reg _second$1#1 ecx; reg _first$1#4 esi; reg _v$1#9 edx; reg t2794#1 ecx; reg _mem$1#3 eax; reg s3380#1 eax; reg _v$1#4 edx; reg _use$1#5 edx; reg _use$1#6 edx; order 110 16 < 18; lines docs/forced/10073630.txt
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
        if (IsCopy(use) && KindOf(use->dst) == 1 && HoldsAll(use->src, mem) && SameAddress1(use->src, mem) && !(use->src->flags & 0x100)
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
                    TupleType(dst->type, SizeOf(dst->type), ALIGN_0);
                    tagSYM *reg = RegOf(*copy);
                    if (!MscCanResizeRegisterToSize(reg, ByteSize(dst)))
                        continue;
                    PpSsaTupReplaceSrc(t, SrcOf(t), Tuple::Copy(*copy, POOL_0));
                    *out = t;
                    return 1;
                }
            }
        }

        // An earlier store to the place: use the register it stored.
        Tuple *stored;
        if (IsCopy(use) && (stored = use->src, KindOf(stored) == 1)) {
            Tuple *store = use->dst;
            unsigned useSize;
            int isFloat;
            unsigned short word;
            if (IsIndirectStore(store) && (word = (unsigned short)use->type.bits, useSize = word & 0xfff, link != &use->src) && useSize <= size) {
                Tuple *load = t->src;
                if (MscCanResizeRegisterToSize(stored->reg, ByteSize(load)) && SameAddress2(store, mem)
                    && (isFloat = IsFloat(store->type), isFloat == IsFloat(mem->get_tupleType())) && !(use->src->flags & 0x100)) {
                    const TupleType &type = use->type;
                    int isVector = IsVectorSized(type, word);
                    const TupleType &loadType = t->get_tupleType();
                    if (isVector == IsVector(loadType) && use->src->reg->offset == 0
                        && MscCanReplaceMemWithReg(t, load, 0, 1) && PpSsaIndir1Covers2(store, load)
                        && PpSsaTupDominatesIndir(use, t, 0, mem) && !PpDstUse(t->src, t)
                        && PpCanPropagateForward(use->src, use, t) && PpCanPropagateForward(use->dst, use, t)) {
                        isFloat = IsFloat(use->type);
                        if (isFloat != IsFloat(loadType))
                            continue;
                        // Built and not used; the original calls the constructor too.
                        TupleType(t->get_tupleTypeBaseType(), t->get_src()->get_tupleTypeSize());
                        PpSsaTupReplaceSrc(t, SrcOf(t), Tuple::Copy(use->src, POOL_0));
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
            if (KindOf(load) != 6 || (FlagsOf(load) & 0x100))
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
            if (!MscCanReplaceMemWithReg(use, load, dst->reg, 1) || !SameAddress3(load, mem))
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
