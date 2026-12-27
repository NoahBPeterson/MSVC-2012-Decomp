// Lowering of a conversion between two types.

enum TyBaseType { TYPE_DUMMY };
enum TyFEAlign { ALIGN_DUMMY };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(unsigned base, unsigned size) { Init((TyBaseType)base, (unsigned short)size, (TyFEAlign)size); }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool IsWiderThan(const TupleType &other) const { return (bits & 0xfff) > (other.bits & 0xfff); }
    static bool EquivType(const TupleType &, const TupleType &);
};

// The matched text is in fgopt/equivtype.cpp. The body stands here again because LoConvert's frame depends on the
// compiler knowing that the addresses it passes do not escape.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

class Tuple;
struct s_realt;
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;         // 0x08
    char field_9[0x18 - 9];
    Tuple *def;                    // 0x18: of a temporary register: the instruction that sets it
    char field_1c[0x64 - 0x1c];
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[2];
    TupleType type;                // 0x10
    char field_14[4];
    Tuple *prev;                   // 0x18
    char field_1c[8];
    tagSYM *sym;                   // 0x24
    tagSYM *reg;                   // 0x28
    char field_2c[4];
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};

extern TupleType g_103fa6fc;       // the type of the condition flags
extern TupleType g_103fa7b8;       // a signed 64-bit integer
extern TupleType g_103fa7bc;       // an unsigned 64-bit integer
extern TupleType g_103fa7c0;
extern TupleType g_103fa7c4;       // the three vector types that stand for a whole XMM register
extern TupleType g_103fa7c8;
extern TupleType g_103fa7cc;
struct s_realt { char bytes[10]; };
extern s_realt Fltwopow64;
extern s_realt Flmaxsignint64;

struct ThreadState {
    char field_8[0x113f4 - 8];
    tagSYM *registers;             // 0x113f4: the register symbols, by number
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagSYM *tls_113f4;     // the same field, by itself

__declspec(noreturn) void assert(const unsigned short *file, int line);
unsigned long MapOpcode(unsigned long opcode);
unsigned long LoMoveOpcode(TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *const_cvt(Tuple *, TupleType, Tuple *);
int RtcMDConvertCheck(Tuple *);
tagSYMBOL *newlabel();
tagSYM *SymMakeTmpVar(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *MscFloatConst(Tuple *, bool);

static __forceinline tagSYM *Registers()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->registers;
}

// Read through a function: among the arguments of a call it is then read before the result of a nested call is pushed.
static __forceinline Tuple *DstOf(Tuple *t) { return t->dst; }

static __forceinline int IsInteger(unsigned base) { return (1 << base) & 0x1e; }

static __forceinline int IsImmediate(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsWholeXmm(const TupleType &type)
{
    return TupleType::EquivType(type, g_103fa7c4) || TupleType::EquivType(type, g_103fa7c8)
        || TupleType::EquivType(type, g_103fa7cc);
}

static __forceinline bool IsShortVector(unsigned base, TupleType type)
{
    return base == 12 && type.Size() <= 16 || base == 13 && type.Size() <= 16 || base == 14 && type.Size() <= 16;
}

// The conversion becomes a move of a whole xmm register, with one type on both sides.
static __forceinline Tuple *MoveWholeXmm(Tuple *t, Tuple *leaf, TupleType type)
{
    leaf->type = type;
    t->opcode = MapOpcode(0x13d);
    if (IsSymbol(leaf) && !(leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1))
        leaf->sym = SymMakeEquiv(leaf->sym, type, 16, 0);
    return t;
}

// The conversion writes a wider register, of which the destination is the low part.
template <class T>
static __forceinline Tuple *WidenDst(Tuple *t, TupleType type, T wide)
{
    tagSYM *sym = SymMakeTmpVar(wide);
    Tuple::MakeUnary(0x13b, type, DstOf(t), Tuple::MakeReg(0x4fb, type, SymMakeEquiv(sym, type, type.Size(), 0), 0),
                     Tuple::InsertAfter, t);
    Tuple *dst = Tuple::MakeReg(0x4fb, wide, sym, 0);
    Tuple::ReplaceDst(t, t->dst, dst);
    t->type = wide;
    return dst;
}

// @ 0x101547d0 forced 0,3,4,5,6,10,12,79,80,7,9,8,11,23,24,25,26,28,29,31,32,33,34,27,13,14,22,30,16,21,35,1,2,15,17,19,20,36,37,38,52,54,56,57,58,59,60,62,63,64,65,67,69,70,71,53,66,39,68,72/18,40,41,42,43,44,45,46,55,61,47,48,49,50,51,77,73,74,75,76,78; frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *LoConvert(Tuple *t)
{
    TupleType type = t->type;
    Tuple *src = t->src;
    unsigned long opcode;

    if (IsImmediate(src)) {
        if (const_cvt(src, type, t)) {
            t->opcode = MapOpcode(LoMoveOpcode(type));
            return t;
        }
    }

    TupleType srcType = src->type;
    unsigned base = type.BaseType();
    if (IsInteger(base)) {
        unsigned srcBase = srcType.BaseType();
        if (IsInteger(srcBase)) {
            if (RtcMDConvertCheck(t))
                return t;
            if (srcBase == 2) {
                if (srcType.Size() == 1)
                    opcode = 0x160;
                else
                    opcode = srcType.Size() != 4 ? 0x162 : 0x161;
            } else {
                if (srcType.Size() == 1)
                    opcode = 0x15b;
                else
                    opcode = srcType.Size() != 4 ? 0x15d : 0x15c;
            }
        } else {
            if (base == 1) {
                if (type.Size() < 4) {
                    TupleType wide = TupleType(1, 4);
                    WidenDst<TupleType>(t, type, wide);
                }
            } else {
                Tuple *dst = WidenDst<const TupleType &>(t, type, g_103fa7b8);
                if (type.Size() == 8) {
                    // From 2^63 on: subtract it (twice at most), and put the high bit back afterwards.
                    Tuple *high = LoMakeTmpVarReg(g_103fa7bc);
                    Tuple *value = LoMakeTmpVarReg(srcType);
                    Tuple *limit = Tuple::MakeFloatConst(srcType, &Flmaxsignint64);
                    Tuple *bit = Tuple::MakeIntConst(g_103fa7bc, 0x8000000000000000);
                    unsigned long move, subtract, compare;
                    if (srcType.Size() == 4) {
                        move = 0x159;
                        subtract = 0x2a2;
                        compare = 0x58;
                    } else {
                        move = 0x154;
                        subtract = 0x2a1;
                        compare = 0x57;
                    }
                    Tuple *label = Tuple::MakeLabel(newlabel());
                    Tuple::MakeInstrNoSrc(0x110, g_103fa7bc, high, Tuple::InsertBefore, t);
                    Tuple::MakeUnary(move, srcType, value, src, Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, src, value);

                    Tuple *flags = Tuple::MakeTmpReg(g_103fa6fc);
                    flags->reg = &tls_113f4[353];
                    Tuple *test = Tuple::MakeBinary(compare, srcType, flags, value, limit, Tuple::InsertBefore, t);
                    flags->sym->def = test;
                    Tuple::MakeBranch(0xff, 7, label, flags, test, Tuple::InsertBefore, t);
                    Tuple::MakeBinary(subtract, srcType, value, value, limit, Tuple::InsertBefore, t);
                    flags = Tuple::MakeTmpReg(g_103fa6fc);
                    flags->reg = &tls_113f4[353];
                    test = Tuple::MakeBinary(compare, srcType, flags, value, limit, Tuple::InsertBefore, t);
                    flags->sym->def = test;
                    Tuple::MakeBranch(0xff, 10, label, flags, test, Tuple::InsertBefore, t);
                    Tuple::MakeBinary(3, g_103fa7bc, high, high, bit, Tuple::InsertBefore, t);
                    Tuple::InsertBefore(t, label);
                    Tuple::MakeBinary(3, g_103fa7bc, dst, dst, high, Tuple::InsertAfter, t);
                }
            }
            if (srcType.Size() == 4)                // with ?: the size is compared as 32 bits, not 16
                opcode = 0x6f;
            else
                opcode = 0x6e;
        }
    } else if (base == 5) {
        Tuple::AppendSrc(t, Tuple::MakePhysReg(0x160, g_103fa7c0));
        unsigned srcBase = srcType.BaseType();
        if (!IsInteger(srcBase)) {
            if (type.IsWiderThan(srcType))
                t->opcode = MapOpcode(0x68);
            else
                t->opcode = MapOpcode(0x65);
            return t;
        } else {
            if (type.Size() == 4)
                t->opcode = MapOpcode(0x67);
            else
                t->opcode = MapOpcode(0x66);
            if (srcBase != 2)
                return t;
            if (srcType.Size() == 4) {
                Tuple *wide = LoMakeTmpVarReg(g_103fa7bc);
                Tuple::MakeUnary(0x161, g_103fa7bc, wide, src, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, src, wide);
            } else {
                // The value is taken as signed: add 2^64 to a negative one.
                Tuple *value = LoMakeTmpVarReg(g_103fa7bc);
                Tuple::MakeUnary(0x13b, g_103fa7bc, value, src, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, src, value);
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple *flags = Tuple::MakeTmpReg(g_103fa6fc);
                flags->reg = &Registers()[353];
                Tuple *test = Tuple::MakeBinary(0x2a4, g_103fa7bc, flags, value, value, Tuple::InsertAfter, t);
                flags->sym->def = test;
                Tuple *branch = Tuple::MakeBranch(0xff, 6, label, flags, test, Tuple::InsertAfter, test);
                Tuple *two64 = Tuple::MakeFloatConst(type, &Fltwopow64);
                opcode = type.Size() == 4 ? 7 : 6;
                Tuple *add = Tuple::MakeBinary(opcode, type, DstOf(t), DstOf(t),
                                               Tuple::MakeSym(0x4fd, type, MscFloatConst(two64, true)),
                                               Tuple::InsertAfter, branch);
                Tuple::Free(two64);
                Tuple::InsertAfter(add, label);
            }
            return t;
        }
    } else {
        bool isFirst = TupleType::EquivType(type, g_103fa7c4);
        if ((isFirst || TupleType::EquivType(type, g_103fa7c8) || TupleType::EquivType(type, g_103fa7cc))
            && IsShortVector(srcType.BaseType(), srcType)) {
            Tuple *dst = t->dst;
            type = TupleType(base, srcType.Size());
            t->type = type;
            return MoveWholeXmm(t, dst, type);
        } else if (IsShortVector(base, type) && IsWholeXmm(srcType)) {
            return MoveWholeXmm(t, src, t->type);
        } else {
            if (isFirst || TupleType::EquivType(type, g_103fa7c8) || TupleType::EquivType(type, g_103fa7cc)) {
                if (!IsWholeXmm(srcType))
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\lower.c", 0x336);
                opcode = 0x327;
            } else {
                if (!IsShortVector(srcType.BaseType(), srcType))
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\lower.c", 0x33b);
                opcode = 0x13d;
            }
            t->opcode = MapOpcode(opcode);
            return t;
        }
    }
    t->opcode = MapOpcode(opcode);
    return t;
}
