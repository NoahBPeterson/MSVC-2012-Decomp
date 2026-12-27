// build: ltcg /O2 /Oy- /GS
// The peepholes of the expression optimizer (optimize.obj): one node of a pure expression tree, its operands already
// done. OptPeeps drops and merges operands, then rewrites the node by its opcode, and starts again on what it made of
// it when that can lead further. Gives the node that stands in the tree now.
//
// The helpers that carry the name of a function of the DLL have its text: OptIdentityCst (src/optimize/
// subq_1004d4d0.cpp) and Tuple::MakeIntConst (src/tuple/makeintconst.cpp), which the profile inlined here at one call
// and at two; IsSameAssociative is the one of src/optimize/pureexpr.cpp.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
#include "real_constant.h"

enum TyBaseType { TY_SIGNED = 1, TY_UNSIGNED = 2, TY_FLOAT = 5 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    union {
        unsigned bits;              // bits 0..11 the size in bytes, 12..16 the base type
        unsigned short size : 12;
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN_DEFAULT); }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    int IsLessPreciseThan(TupleType other) const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
// As in src/tupleType/init.cpp. It stands here because the whole-program link knows that it leaves ecx alone.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
// A second caller keeps the link from folding constant arguments into Init. Not in the original.
TupleType AnyType(TyBaseType base, unsigned short size) { return TupleType(base, size); }

class Tuple;

// The symbol behind a register, temporary or address operand.
struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *base;                   // +0x0c: the symbol this one is part of; itself when it stands alone
    tagSYM *nextEquiv;              // +0x10: the next symbol that overlaps it
    int field_14;
    Tuple *definition;              // +0x18: the one tuple that defines it, when it has only one
    char field_1c[8];
    long size;                      // +0x24
    long offset;                    // +0x28: the offset inside the base

    __forceinline Tuple *Definition() { Tuple *&value = definition; __assume(&value != 0); return value; }
};

#pragma pack(push, 4)
class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d: 1 for an instruction
    unsigned char allocationFlags;
    unsigned char condition : 5;    // +0x0f: a branch's condition code
    unsigned char field_f_5 : 3;
    TupleType type;                 // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    unsigned short field_1c;
    unsigned short operandFlags;    // +0x1e
    unsigned short line;
    unsigned short field_22;
    union {
        s_realt real;               // +0x24 of a floating constant
        struct {
            union {
                tagSYM *sym;        // +0x24 of a leaf
                unsigned char mode; // +0x24 of an instruction: 2 for a pure expression
            };
            union {
                __int64 ival;       // +0x28 of an integer constant
                tagSYM *reg;        // +0x28 of a register operand
            };
        };
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    unsigned char expressionFlags;  // +0x38
    char field_39[3];
    unsigned char relation;         // +0x3c of a question: its condition code

    // Each of these is a read of its own: equal ones are not merged (docs/codegen.md, "Reading fields"). What the
    // __assume says holds anyway. Used where the original loads a field again; how it wrote these reads is not known.
    __forceinline unsigned char Kind() const { unsigned char value = kind; __assume(this != 0); return value; }
    __forceinline unsigned Bits() const { unsigned value = type.bits; __assume(this != 0); return value; }
    __forceinline __int64 Ival() const { __int64 value = ival; __assume(this != 0); return value; }
    __forceinline Tuple *Src() { Tuple *&value = src; __assume(&value != 0); return value; }
    __forceinline tagSYM *Sym() { tagSYM *&value = sym; __assume(&value != 0); return value; }
    __forceinline Tuple *Next() { Tuple *&value = next; __assume(&value != 0); return value; }

    unsigned char get_kind();
    TupleType &get_tupleType();
    static unsigned char IsOpcodeCommutative(unsigned long opcode);
    static __int64 FixIval(__int64 value, TupleType type);
    static int CmpIval(Tuple *t, __int64 value);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    __declspec(noalias) static Tuple *MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *InsertAfterLeaf(Tuple *t, Tuple *after, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
    static void TransferSrcs(Tuple *to, Tuple *from);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *MakeCondSetterList(Tuple *branch, Tuple *compare);
    static void RemoveFromCondSetterList(Tuple *branch, Tuple *compare);
    static void Free(Tuple *t);
    static void FreeList(Tuple *t);
};
#pragma pack(pop)

// An integer constant as the free list hands it out: the base carries the vfptr.
#pragma pack(push, 4)
struct TupleBase {
    __forceinline TupleBase() {}
    __forceinline TupleBase(unsigned char k) : kind(k) {}
    virtual int virtual_function_to_aid_debuggability();
    TupleBase *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;
    int field_14[4];
};
class IntConstTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;                   // +0x28
    __forceinline IntConstTuple() : TupleBase(7) {}
};
#pragma pack(pop)

enum {
    OPCONVERT = 0x514,
    OPNOT = 0x515,
    OPNEG = 0x516,
    OPPAREN = 0x517,                // a parenthesis kept for floating-point rounding
    OPOVCHECK = 0x51c,              // named by its place in the older compilers' order
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPDIV = 0x534,
    OPREM = 0x535,
    OPSHR = 0x537,
    OPCMP = 0x53d,
    OPQUESTION = 0x552,             // compare, value when it holds, value when it does not
};
enum {
    KIND_DATA_ADDR = 3,
    KIND_CODE_ADDR = 4,
    KIND_INT_CONST = 7,
    KIND_FLOAT_CONST = 8,
};
enum { CC_EQ = 1, CC_NE = 2 };
enum { INTRIN_ROTL = 0x9f, INTRIN_ROTR = 0xa0 };

// The floating-point model's questions, as far as this function shows what they permit.
enum FPMOperation {
    FPM_DROP_ZERO = 3,              // x + 0 is x, x - x is 0
    FPM_RECIPROCAL = 6,             // x / c is x * (1 / c)
    FPM_EXACT_RECIPROCAL = 7,       // the same when c is a power of two
    FPM_DROP_CONVERT = 0x1c,
    FPM_NARROW_TREE = 0x20,         // a double operation on widened singles may be done in single
    FPM_FOLD = 0x21,
};

// The compiler's thread-local state, with the fields used here. The one-file link places this definition at offset 0 of
// the thread's block, where the state starts in the original; the optimizer's part of it starts at offset 8.
struct OptState {
    char field_8[0x7bc - 8];
    TupleBase *freeIntConsts;       // +0x7bc
    char field_7c0[0xf6e8 - 0x7c0];
    Tuple *statement;               // +0xf6e8: the return or branch whose operand tree is optimised, else 0
    int changed;                    // +0xf6ec: a rewrite changed the tree
    char field_f6f0[4];
    int optPass;                    // +0xf6f4: the OptFuncExpr pass (1 or 2) while it runs, else 0
    int round;                      // +0xf6f8: the round OptPureExpr is in, 1 to 3, else 0
    char field_f6fc[0x1073c - 0xf6fc];
    int pogo;                       // +0x1073c: a profile is used or made
    char field_10740[0x123f4 - 0x10740];
    int wvm;                        // +0x123f4
};
struct ThreadState {
    char field_0[8];
    OptState opt;
};
__declspec(thread) ThreadState tls_0;

// The state reached through its address (docs/codegen.md, "Thread-local state").
static __forceinline OptState *State()
{
    OptState *state = &tls_0.opt;
    __assume(state != 0);
    return state;
}

// The same for the whole state.
static __forceinline ThreadState *Thread()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

extern TupleType g_103e81f0;        // double
extern TupleType g_103e81fc;        // single
extern s_realt Flzero, Flone;
extern const unsigned char TupCCInverse[];

char *getmem(unsigned pool, unsigned bytes);
unsigned long MapOpcode(unsigned long opcode);
unsigned char FPMOperationIsAllowed(FPMOperation operation);
unsigned char FPMIsTupAssociative(unsigned long opcode);
unsigned char FPMIsPowTwo(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *t);
int SduTreeQuerySideEffect(Tuple *t);
int MscIsQuestionable(TupleType type, Tuple *compare, Tuple *yes, Tuple *no, unsigned char relation, int, bool);
void PogoFixCBranch(Tuple *branch, unsigned char relation);
Tuple *OptPeeps(Tuple *t, Tuple *parent);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent);
int OptTryNeg(Tuple *t, Tuple *parent, int mode);
int OptHoistOutSideEffect(Tuple *t);
int OptAreEqualTrees(Tuple *a, Tuple *b);
int OptIsPositive(Tuple *t);
int OptShlToMul(Tuple *t);
int OptDoubleConstMakeSingle(Tuple *t);
void OptRetypeOp(Tuple *t, TupleType type);
void OptPushCstMask(Tuple *t, Tuple *src, unsigned __int64 mask);
__int64 OptAndMask(Tuple *t);
__int64 OptLog2(unsigned __int64 value);
Tuple *OptExtractUnsigned(Tuple *t, Tuple *parent);
Tuple *OptShiftRightByOffset(Tuple *t, int width);
Tuple *OptFoldShifts(Tuple *src, Tuple *srcParent, Tuple *t, Tuple *parent);
Tuple *OptRotatePeep(Tuple *parent, Tuple *t, unsigned short intrinsic);
Tuple *OptSimpleQopPeeps(Tuple *t, Tuple *parent);
Tuple *OptSingleBitQop(Tuple *t, Tuple *parent);

// Finished bodies of small callees, from the files named: the whole-program link knows from them which registers a call
// leaves alone, and the original's code relies on it.
// They are built for size, as the original's FixIval (`push 8; pop esi`) and TransferSrcs (`and [edx+30h], 0`) are.
// src/fmath/real.cpp
#pragma optimize("s", on)
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}
// Another caller, as the other objects have: without one the link folds the mask into _FMcompare.
int CompareReals(const s_realt *a, const s_realt *b)
{
    return _FMcompare(4, a, b) ? -1 : _FMcompare(2, a, b);
}
// Stand-in for the one in src/fmath/real.cpp, with the store of _FMput in line: it writes the one result and no more.
extern "C" __declspec(noinline) int __cdecl _FMdiv(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double stored = b->value;
    double divisor = stored;
    if (divisor == 0)
        return 1;
    stored = a->value;
    short precision = a->precision >= b->precision ? a->precision : b->precision;
    out->value = stored / divisor;
    out->precision = precision;
    return round;
}
// The original's table of these is what keeps their arguments on the stack.
typedef int (__cdecl *RealOp)(const s_realt *, const s_realt *, s_realt *, int);
extern const RealOp RealOps[] = { _FMdiv };
enum { FM_EQUAL = 1 };

// src/optimize/hasconst.cpp
__declspec(noinline) Tuple *OptHasConst(Tuple *list)
{
    for (; list; list = list->next)
        if (list->kind == 7 || list->kind == 8)
            return list;
    return 0;
}
// A short form of the one in src/tuple/leaf_constructors.cpp.
__declspec(noinline) Tuple *Tuple::MakeFloatConst(TupleType type, s_realt *value)
{
    Tuple *t = (Tuple *)getmem(8, sizeof(Tuple));
    t->opcode = MapOpcode(0x4f9);
    t->type = type;
    t->real = *value;
    return t;
}
// src/optimize/retype.cpp
__declspec(noinline) void OptRetypeOp(Tuple *t, TupleType type)
{
    t->type = type;
    t = t->dst;
    t->type = type;
    tagSYM *sym = t->sym;
    sym->type = type;
    sym->size = type.bits & 0xfff;
}
// src/tuple/transfersrcs.cpp
__declspec(noinline) void Tuple::TransferSrcs(Tuple *to, Tuple *from)
{
    Tuple *last = 0;
    for (Tuple *t = to->src; t; t = t->next)
        last = t;
    if (!last)
        to->src = from->src;
    else
        last->next = from->src;
    unsigned char flags = from->expressionFlags;
    from->src = 0;
    to->expressionFlags |= flags & 1;
}
// src/tupleGetSet/operands.cpp
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) TupleType &Tuple::get_tupleType() { return type; }

// src/tuple/fix_integer.cpp
__declspec(noinline) __int64 Tuple::FixIval(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}
// A stand-in for the one in src/optimize/unary_insert.cpp, with calls where that has its steps in line. The callers
// here all pass OPNEG (0x516), and so the link puts it into the body and drops the argument, as in the original.
Tuple *OptTupMakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple::Insert insert, Tuple *where);
__declspec(noinline) Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent)
{
    if (parent)
        Tuple::UnlinkSrc(parent, src);
    Tuple *unary = OptTupMakeTmpUnary(opcode, src->type, src, 0, 0);
    if (parent)
        Tuple::InsertAfterLeaf(parent, src, unary);
    return unary;
}
#pragma optimize("", on)

// The mask is kept in a local and returned by value: that keeps the `and` (docs/codegen.md). The bound is true of any
// value cut with a positive mask.
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << t->Kind()) & kinds;
    __assume(mask <= kinds);
    return mask;
}
#define IS_REG(t)   KindMask(t, 0x6)    // kinds 1 and 2: register or temporary
#define IS_CONST(t) KindMask(t, 0x180)  // kinds 7 and 8
#define IS_LEAF(t)  KindMask(t, 0xffe)  // kinds 1 to 11

// Base types 1 to 4: integers and pointers.
static __forceinline int IsInteger(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    __assume(mask <= 0x1e);
    return mask;
}
// The same, tested on the spot.
static __forceinline bool IsIntegerType(TupleType type) { return ((1u << type.BaseType()) & 0x1e) != 0; }
static __forceinline bool IsSigned(const TupleType &type) { return (type.bits & 0x1f000) == 0x1000; }
static __forceinline int IsUnsigned(const TupleType &type) { return (type.bits & 0x1f000) == 0x2000; }
static __forceinline bool IsFloat(const TupleType &type) { return (type.bits & 0x1f000) == 0x5000; }
// Base type 5, and 12 and 13 up to 16 bytes: a constant of these is a floating constant.
static __forceinline bool HasFloatConsts(const TupleType &type)
{
    return type.BaseType() == 5 || (type.BaseType() == 12 && type.Size() <= 16)
        || (type.BaseType() == 13 && type.Size() <= 16);
}
// The same tests on a type word that was read on its own.
static __forceinline int IsIntegerWord(unsigned bits)
{
    int mask = (1 << ((bits >> 12) & 0x1f)) & 0x1e;
    __assume(mask <= 0x1e);
    return mask;
}
static __forceinline bool IsFloatWord(unsigned bits) { return (bits & 0x1f000) == 0x5000; }
static __forceinline bool IsPowerOfTwo(__int64 value) { return value > 0 && (value & (value - 1)) == 0; }

// The size of the largest integer a register operation takes here.
static __forceinline int MaxIntSize()
{
    if (Thread()->opt.wvm)
        return 4;
    return 8;
}

// Tuple::CmpIval (src/tuple/cmpival.cpp), in line in the profiled build where it runs often.
static __forceinline int CompareIval(Tuple *t, __int64 value)
{
    __int64 fixed = Tuple::FixIval(value, t->type);
    if (t->Ival() == fixed)
        return 0;
    if (t->Ival() < fixed)
        return -1;
    return 1;
}

// The tuple that defines a temporary: every symbol that overlaps it is told when there are such.
#define SET_DEFINITION(s, t) \
    if ((s)->base->nextEquiv) SymSetSyDef((s), (t)); else (s)->definition = (t)

// Tuple::FixIval, in line in MakeIntConst.
static __forceinline __int64 CutToType(__int64 value, TupleType type)
{
    int shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 2 || base == 4)
        value &= ~0ULL >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}
// Tuple::MakeIntConst without the value.
static __forceinline Tuple *NewIntConst(TupleType type)
{
    TupleBase *p = tls_0.opt.freeIntConsts;
    if (p) {
        tls_0.opt.freeIntConsts = p->next;
        memset(p, 0, sizeof(IntConstTuple));
    } else {
        p = (TupleBase *)getmem(0, sizeof(IntConstTuple));
    }
    p->allocationFlags |= 1;
    IntConstTuple *t = ::new (p) IntConstTuple;
    t->opcode = 0x4f7;
    t->type = type;
    return (Tuple *)t;
}

// OptIdentityCst: the constant c with x op c == x, or 0.
static __forceinline Tuple *OptIdentityCst(unsigned long op, TupleType ty)
{
    if (IsIntegerType(ty)) {
        switch (op) {
        case OPMUL: case OPDIV:
            return Tuple::MakeIntConst(ty, 1);
        case OPADD: case OPSUB: case OPSHL: case OPOR: case OPXOR: case OPSHR: {
            Tuple *zero = NewIntConst(ty);
            zero->ival = CutToType(0, ty);
            return zero;
        }
        case OPAND:
            return Tuple::MakeIntConst(ty, Tuple::FixIval(-1, ty));
        }
        return 0;
    }
    if (HasFloatConsts(ty)) {
        s_realt value;
        switch (op) {
        case OPADD: case OPSUB:
            if (!FPMOperationIsAllowed(FPM_DROP_ZERO))
                return 0;
            value = Flzero;
            break;
        case OPMUL: case OPDIV:
            value = Flone;
            break;
        default:
            return 0;
        }
        return Tuple::MakeFloatConst(ty, &value);
    }
    return 0;
}
// Is this constant operand of t the one that changes nothing?
static __forceinline int IsIdentityCst(Tuple *t, Tuple *src)
{
    int result;
    Tuple *identity = OptIdentityCst(t->opcode, t->type);
    if (HasFloatConsts(t->type))
        result = identity && _FMcompare(FM_EQUAL, &src->real, &identity->real);
    else
        result = identity && src->Ival() == identity->Ival();
    if (identity)
        Tuple::Free(identity);
    return result;
}
// Tuple::IsOpcodeCommutative and Tuple::IsOpcodeUnary, in line.
static __forceinline bool IsCommutative(unsigned long op)
{
    switch (op) {
    case OPADD: case OPMUL: case OPAND: case OPOR: case OPXOR: case 0x53f: case 0x540:
        return true;
    default:
        return false;
    }
}
static __forceinline bool IsUnary(unsigned long op)
{
    switch (op) {
    case 0x50d: case 0x50f: case 0x510:
    case 0x512: case 0x513: case 0x514: case 0x515:
    case 0x516: case 0x517: case 0x518: case 0x519:
    case 0x51c: case 0x51d:
    case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        return true;
    default:
        return false;
    }
}

// Reads the type word of its own.
static __forceinline unsigned BitsOf(Tuple *t)
{
    const unsigned &bits = t->type.bits;
    __assume(&bits != 0);
    return bits;
}
// Whether the operands of an instruction all have its size (a leaf has none).
static __forceinline bool SourcesHaveSize(Tuple *t)
{
    if (t->flags & 1) {
        for (Tuple *src = t->src; src; src = src->next)
            if (src->type.Size() != t->type.Size())
                return false;
    }
    return true;
}
// May the operands of `tree` become operands of `t`?
static __forceinline bool IsSameAssociative(Tuple *t, Tuple *tree)
{
    if (t->type.bits != tree->type.bits || !SourcesHaveSize(tree))
        return false;
    if ((BitsOf(t) & 0x1f000) == 0x5000)
        return t->opcode == tree->opcode && FPMIsTupAssociative(tree->opcode);
    return t->opcode == tree->opcode && Tuple::IsOpcodeCommutative(tree->opcode);
}

static __forceinline Tuple *MakeZero(TupleType type)
{
    if (IsIntegerType(type))
        return Tuple::MakeIntConst(type, 0);
    return Tuple::MakeFloatConst(type, &Flzero);
}

// May convert(convert x) go without the inner type?
static __forceinline bool CanSkipConvert(Tuple *t, Tuple *inner)
{
    // Precision that the inner type takes away and the outer one gives back is lost.
    if (inner->type.IsLessPreciseThan(t->type) && inner->type.IsLessPreciseThan(inner->src->type))
        return false;
    if (IsFloatWord(inner->Bits()) && IsFloatWord(inner->src->Bits()) && !FPMOperationIsAllowed(FPM_DROP_CONVERT))
        return false;
    unsigned base = (inner->Bits() >> 12) & 0x1f;
    int integer = (1 << base) & 0x1e;
    if (integer && IsIntegerWord(inner->src->Bits())) {
        if (base == TY_UNSIGNED && (inner->src->Bits() & 0x1f000) == 0x1000)
            return false;
        if (inner->src->type.size == inner->type.size && base == TY_SIGNED && (inner->src->Bits() & 0x1f000) == 0x2000)
            return false;
    }
    // A float cut to an integer: only when the outer type is the same integer.
    if (IsFloatWord(inner->src->Bits()) && integer && IsInteger(t->type)) {
        if (inner->type.size != t->type.size)
            return false;
        int isUnsigned = base == TY_UNSIGNED;
        if (isUnsigned != IsUnsigned(t->get_tupleType()))
            return false;
    }
    return true;
}

// Can the reciprocal of this divisor take its place?
static __forceinline bool MayUseReciprocal(Tuple *t)
{
    return (FPMOperationIsAllowed(FPM_EXACT_RECIPROCAL) && FPMIsPowTwo(t->src->next))
        || FPMOperationIsAllowed(FPM_RECIPROCAL);
}

// The type for a count of a shift: the operand's own, cut to what a register holds.
static __forceinline TupleType RegisterType(const TupleType &type)
{
    return type.Size() > MaxIntSize()
        ? (IsSigned(type) ? TupleType(TY_SIGNED, MaxIntSize()) : TupleType(TY_UNSIGNED, MaxIntSize())) : type;
}

// The condition code of the compare on top of the tree: that of the question it belongs to, or of the branch.
static __forceinline unsigned char RelationOf(Tuple *parent)
{
    if (parent)
        return parent->relation;
    return State()->statement->condition;
}

// The condition code of the branch whose tree this is.
static __forceinline void SetCondition(unsigned char relation)
{
    tls_0.opt.statement->condition = relation;
}

// Do the two values of a question differ for certain? An address is never 0.
static __forceinline bool AreDifferentConsts(Tuple *yes, Tuple *no)
{
    return (yes->kind == KIND_INT_CONST && no->kind == KIND_INT_CONST && yes->Ival() != no->Ival())
        || (no->kind == KIND_CODE_ADDR && yes->kind == KIND_INT_CONST && yes->ival == 0)
        || (yes->kind == KIND_CODE_ADDR && no->kind == KIND_INT_CONST && no->ival == 0);
}
// (compare ? yes : no) == value: the condition code under which `compare` alone says the same. False when the value is
// neither of the two.
static __forceinline bool FoldRelation(Tuple *question, Tuple *yes, Tuple *no, Tuple *value,
                                       unsigned char relation, unsigned char &result)
{
    if (no->kind == KIND_INT_CONST && no->Ival() == value->Ival())
    {
        result = question->relation;
        if (relation == CC_EQ)
            result = TupCCInverse[result];
    }
    else if (yes->kind == KIND_INT_CONST && yes->Ival() == value->Ival())
    {
        result = question->relation;
        if (relation == CC_NE)
            result = TupCCInverse[result];
    }
    else
        return false;
    return true;
}

// @ 0x100aca70 forced 0,1,2,3,4,18,19,20,21,22,23,24,25,26,5,6,7,8,9,10,17,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,58,59,60,61,62,63,69,70,71,72,77,78,79,73,74,75,12,13,14,15,16,98,150,57,81,82,83,84,85,27,28,29,30,99,100,87,88,89,90,76,111,112,113,86,212,101,102,103,104,105,106,108,109,110,107,142,143,314,315,316,352,353,356,357,91,118,119,144,145,146,147,148,92,93,94,95,295,116,117,210,211,96,97,114,115,187,65,135,128,64,122,123,124,125,126,127,129,130,131,132,133,134,141,151,152,161,162,163,164,165,166,167,177,178,264,265,266,267,423,424,179,180,262,137,138,139,263,140,220,221,222,168,169,170,171,153,154,155,156,157,186,158,159,181,182,185~,52,53,54,55,56,67,68,136,11~,202,203,204,205,206,207,208,209,236,237,238,239,358,359,223,224,225,226,227,172,173,174,329,330,331,375,332,333,334,335,367,368,369,379,380,175,176,391,188,228,229,230,231,232,233,234,235,296,297,337,338,372,339,160,345,346,347,80,191,268,269,270,271,272,283,284,286,287,317,318,319,320,321,397,398,461,381,213,214,215,216,308,309,310,311,312,189,190,402,403,409,410,404,405,406,407,408,258,259,260,192,193,194,195,196,197,198,199,200,201,247,248,249,250,251,252,253,254,255,256,257,336,149~,288,285~,120,121,389,390,298,299,300,301,302,303,340,341,342,343,217,218,219,292,293,294,382,383,289,290,376,400,305,306,307,280,273,274,275,276,277,278,279,261,313,360,361,362,399,363,377,378,502,503,322,281,282,364,365,373,366,374,183,184,241,242,401,348,349,350,351,504,505,323,324,325,326,327,328,386,387,388,244,245,246,240,370,371,354,355~,393,394,395,396,411,384,392,458,243/412,413,414,415,416,417,418,419,66~,420,421,422,291,425,426,427,428,429,430,431,432,433,434,435,436,437,438,439,385,440,441,442,443,304,344,444,445,446,447,448,449,450,451,452,453,454,455,456,457,459,460,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,495,496,497,498,499,500,501; lines docs/forced/100aca70.txt
Tuple *OptPeeps(Tuple *t, Tuple *parent)
{
    if (IS_LEAF(t))
        return t;

    Tuple *src, *next;
    for (src = t->src; src; src = next) {
        next = src->next;
        if (t->src == src && !next)
            break;
        // The first operand of an operator that is not commutative stays what it is.
        if (IS_CONST(src) && (src != t->src || IsCommutative(t->opcode))) {
            int identity = IsIdentityCst(t, src);
            // And the one that decides the result, x op c == c, if the operator has one?
            int absorbing;
            Tuple *absorbingCst;
            TupleType type = t->type;
            switch (t->opcode) {
            case OPOR:
                absorbingCst = Tuple::MakeIntConst(type, Tuple::FixIval(-1, type));
                break;
            case OPMUL: case OPAND:
                if (IsIntegerType(type)) {
                    absorbingCst = NewIntConst(type);
                    absorbingCst->ival = Tuple::FixIval(0, type);
                    break;
                }
                // fall through
            default:
                absorbingCst = 0;
            }
            if (IsFloat(t->type))
                absorbing = absorbingCst && _FMcompare(FM_EQUAL, &src->real, &absorbingCst->real);
            else
                absorbing = absorbingCst && src->Ival() == absorbingCst->Ival();
            if (absorbingCst)
                Tuple::Free(absorbingCst);
            if (identity) {                             // x + 0 -> x
                OptHoistOutSideEffect(src);
                Tuple::RemoveSrc(t, src);
                State()->changed = 1;
            } else if (absorbing) {                     // x * 0 -> 0
                Tuple::UnlinkSrc(t, src);
                OptHoistOutSideEffect(t);
                if (t->src)
                    Tuple::FreeList(t->src);
                t->src = src;
                t = OptLiftSrc(t, parent);
                tls_0.opt.changed = 1;
                return t;
            }
        } else if (IsSameAssociative(t, src)) {         // x + (y + z) -> x + y + z
            if (!next)
                next = src->src;
            Tuple::TransferSrcs(t, src);
            Tuple::RemoveSrc(t, src);
        }
    }

    src = t->src;
    if (!src->Next() && !IsUnary(t->opcode)) {            // one operand left: the node is that operand
        t = OptLiftSrc(t, parent);
        return OptPeeps(t, parent);
    }
    next = src->Next();

    switch (t->opcode) {
    case OPADD:
        for (; src; src = next) {
            next = src->next;
            if (src->opcode == OPNEG) {
                Tuple *otherNext;
                for (Tuple *other = t->src; other; other = otherNext) {
                    otherNext = other->next;
                    if (src == other)
                        continue;
                    if (!Tuple::CmpInstrs(other, src->src) && !SduTreeQuerySideEffect(other)) {     // x + -x -> 0
                        OptHoistOutSideEffect(other);
                        Tuple::RemoveSrc(t, other);
                        OptHoistOutSideEffect(src);
                        Tuple::ReplaceSrc(t, src, MakeZero(src->type));
                        tls_0.opt.changed = 1;
                        return OptPeeps(t, parent);
                    }
                    // (&s + a) - (&s + b) -> a - b
                    if (other->kind == KIND_DATA_ADDR && src->src->get_kind() == KIND_DATA_ADDR
                        && other->sym->base == src->src->sym->base) {
                        Tuple *distance = Tuple::MakeIntConst(t->type, other->sym->offset - src->src->sym->offset);
                        if (next == other)
                            next = otherNext;
                        Tuple::RemoveSrc(t, other);
                        Tuple::ReplaceSrc(t, src, distance);
                        tls_0.opt.changed = 1;
                        break;
                    }
                }
            }
        }
        break;

    case OPDIV:
        // x / c -> x * (1 / c)
        if (IsFloat(t->type) && src->Next() && !src->Next()->next && src->Next()->Kind() == KIND_FLOAT_CONST
            && !_FMcompare(FM_EQUAL, &src->Next()->real, &Flzero) && MayUseReciprocal(t)) {
            s_realt real;
            t->opcode = MapOpcode(OPMUL);
            Tuple *divisor = t->src->next;
            _FMdiv(&Flone, &divisor->real, &real, FPMOperationIsAllowed(FPM_FOLD));
            Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeFloatConst(t->src->next->type, &real));
            tls_0.opt.changed = 1;
            return t;
        }
        // fall through: signs move the same way through a division
    case OPMUL: {
        Tuple *prev = 0;
        src = t->src;
        while (src) {
            if (t->opcode == OPMUL) {
                if ((src->opcode == OPSHR || src->opcode == OPSHL) && OptHasConst(t->src)) {
                    if (src->opcode == OPSHL && OptShlToMul(src)) {     // (x << c1) * c2 -> x * 2^c1 * c2
                        Tuple::TransferSrcs(t, src);
                        Tuple::RemoveSrc(t, src);
                        return OptConstFold(t, parent);
                    }
                } else if (State()->optPass && IsFloat(src->type) && src->opcode == OPDIV) {
                    Tuple *numerator = src->src;
                    if (!numerator->next->next && numerator->kind == KIND_FLOAT_CONST
                        && _FMcompare(FM_EQUAL, &numerator->real, &Flone)
                        && ((t->src->next->Kind() == KIND_FLOAT_CONST && FPMOperationIsAllowed(FPM_EXACT_RECIPROCAL)
                                && FPMIsPowTwo(t->src->next))
                            || FPMOperationIsAllowed(FPM_RECIPROCAL))) {
                        // (1 / y) * x -> x / y
                        if (!prev)
                            prev = src->next;
                        Tuple::UnlinkSrc(t, prev);
                        Tuple::ReplaceSrc(src, src->src, prev);
                        if (t->src->next)
                            return t;
                        Tuple::UnlinkSrc(t, src);
                        if (parent) {
                            Tuple::InsertAfterLeaf(parent, t, src);
                            Tuple::RemoveSrc(parent, t);
                        } else
                            Tuple::Free(t);
                        return src;
                    }
                }
            } else {
                Tuple *first = t->src;
                if (first->next == src && src->kind == KIND_INT_CONST && IsPowerOfTwo(src->ival)) {
                    if (src->ival == 0)
                        return t;
                    if (IsUnsigned(t->type) || OptIsPositive(first)) {      // x / 2^n -> x >> n
                        TupleType type = RegisterType(t->type);
                        src->ival = Tuple::FixIval(OptLog2(src->ival), type);
                        src->type = type;
                        t->opcode = MapOpcode(OPSHR);
                        t->src = first;
                        first->next = src;
                        src->next = 0;
                        tls_0.opt.changed = 1;
                        return OptPeeps(t, parent);
                    }
                }
                if (IsUnsigned(t->type)) {
                    src = src->next;
                    continue;
                }
            }
            if (src->opcode == OPNEG) {                 // -x * y -> -(x * y)
                OptLiftSrc(src, t);
                tls_0.opt.changed = 1;
                t = OptPeeps(t, parent);
                t = OptInsertUnary(OPNEG, t, parent);
                // OptInsertUnary never returns 0. Measured: without this `parent` and its /GS copy become two values.
                return OptPeeps(t, parent);
            }
            if (src->kind == KIND_INT_CONST) {
                if (!CompareIval(src, -1) && (t->opcode == OPMUL || src != t->src)) {
                    // x * -1 -> -x
                    Tuple::RemoveSrc(t, src);
                    t = OptPeeps(t, parent);
                    t = OptInsertUnary(OPNEG, t, parent);
                    // as in the case above
                    return OptPeeps(t, parent);
                }
                if (IsUnsigned(src->type)
                    && (unsigned __int64)Tuple::FixIval(-src->ival, src->type) < (unsigned __int64)src->ival) {
                    // The negated constant is the smaller one: negate it when another operand takes the sign.
                    Tuple::UnlinkSrc(t, src);
                    if (OptTryNeg(t, parent, 1)) {
                        Tuple::AppendSrc(t, src);
                        OptConstFold(OptInsertUnary(OPNEG, src, t), t);
                    } else
                        Tuple::AppendSrc(t, src);
                    return t;
                }
                if (IsSigned(src->type) && OptTryNeg(t, parent, 0)) {
                    OptConstFold(OptInsertUnary(OPNEG, src, t), t);
                    return t;
                }
            }
            prev = src;
            src = src->next;
        }
        break;
    }

    case OPNEG:                                         // the negation goes into its operand
        if (OptTryNeg(src, t, (tls_0.opt.round == 3) + 2)) {
            t = OptLiftSrc(t, parent);
            tls_0.opt.changed = 1;
            return t;
        }
        break;

    case OPNOT:
        if (src->opcode == OPNOT) {                     // ~~x -> x
            t = OptLiftSrc(OptLiftSrc(t, parent), parent);
            tls_0.opt.changed = 1;
            return t;
        }
        if (src->opcode == OPNEG) {                     // ~-x -> x - 1
            OptLiftSrc(src, t);
            t->opcode = MapOpcode(OPADD);
            Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, -1));
            tls_0.opt.changed = 1;
            return OptPeeps(t, parent);
        }
        break;

    case OPSUB:
        if (OptAreEqualTrees(src, next) && (!IsFloat(src->type) || FPMOperationIsAllowed(FPM_DROP_ZERO))) {     // x - x -> 0
            OptHoistOutSideEffect(t);
            if (parent)
                t = Tuple::ReplaceSrc(parent, t, MakeZero(t->type));
            else
                t = MakeZero(t->type);
            tls_0.opt.changed = 1;
            return t;
        }
        if ((src->kind == KIND_INT_CONST && src->ival == 0)
            || (src->kind == KIND_FLOAT_CONST && FPMOperationIsAllowed(FPM_DROP_ZERO)
                && _FMcompare(FM_EQUAL, &src->real, &Flzero))) {        // 0 - x -> -x
            OptInsertUnary(OPNEG, next, t);
            Tuple::RemoveSrc(t, src);
            t = OptLiftSrc(t, parent);
            tls_0.opt.changed = 1;
            return t;
        }
        if (src->kind == KIND_DATA_ADDR && next->kind == KIND_DATA_ADDR && src->sym->base == next->sym->base) {
            // (&s + a) - (&s + b) -> a - b
            Tuple *distance = Tuple::MakeIntConst(t->type, src->sym->offset - next->sym->offset);
            if (parent)
                distance = Tuple::ReplaceSrc(parent, t, distance);
            tls_0.opt.changed = 1;
            return distance;
        }
        break;

    case OPSHR:
        if (tls_0.opt.optPass == 2) {                       // (x >> 8) & 0xff and the like: a load of the byte
            Tuple *load = OptShiftRightByOffset(t, 0);
            if (load) {
                tls_0.opt.changed = 1;
                return load;
            }
        }
        // The two shifts share what follows. The block is entered only through its case label.
        if (0) {
    case OPSHL:
            if (src->opcode == OPMUL && OptHasConst(src->src) && OptShlToMul(t)) {  // (x * c1) << c2 -> x * c1 * 2^c2
                Tuple::TransferSrcs(t, src);
                Tuple::RemoveSrc(t, src);
                tls_0.opt.changed = 1;
                return OptConstFold(t, parent);
            }
        }
        if (src->opcode == t->opcode) {
            if (next->kind != KIND_INT_CONST)
                return t;
            Tuple *value = src->src;
            if (value->Next()->Kind() == KIND_INT_CONST) {  // (x >> c1) >> c2 -> x >> (c1 + c2)
                Tuple *count = value->next;
                t->src = value;
                value->next = src;
                src->next = 0;
                src->opcode = MapOpcode(OPADD);
                if (src->type.Size() > MaxIntSize()) {
                    TupleType type(TY_SIGNED, MaxIntSize());
                    src->type = type;
                    Tuple::ChangeLeafType(src->dst, type);
                    src->dst->reg = src->dst->sym;
                }
                Tuple::ChangeLeafType(count, src->dst->type);
                Tuple::ChangeLeafType(next, src->dst->type);
                src->src = count;
                count->next = next;
                next->next = 0;
                tls_0.opt.changed = 1;
                OptConstFold(src, t);
                return t;
            }
        }
        if (next->kind != KIND_INT_CONST)
            return t;
        // Every bit is shifted out.
        if (next->ival >= t->type.Size() * 8) {
            if (t->opcode == OPSHR && IsSigned(t->type)) {
                Tuple::ReplaceSrc(t, next, Tuple::MakeIntConst(t->type, t->type.Size() * 8 - 1));
            } else {
                Tuple *zero = Tuple::MakeIntConst(t->type, 0);
                OptHoistOutSideEffect(t);
                if (parent)
                    Tuple::ReplaceSrc(parent, t, zero);
                else
                    Tuple::Free(t);
                t = zero;
            }
            tls_0.opt.changed = 1;
            break;
        } else {
            Tuple *folded = OptFoldShifts(src, 0, t, parent);
            if (folded) {
                tls_0.opt.changed = 1;
                t = folded;
                break;
            }
            OptPushCstMask(t, src, OptAndMask(t));      // the bits that are shifted out need not be computed
            return t;
        }

    case OPREM: {
        if (next->kind == KIND_INT_CONST) {
            if (next->ival == 0)
                break;
            if (next->ival == 1) {                      // x % 1 -> 0
                OptHoistOutSideEffect(t);
                if (parent)
                    t = Tuple::ReplaceSrc(parent, t, MakeZero(t->type));
                else {
                    TupleType type = t->type;
                    Tuple::Free(t);
                    t = MakeZero(type);
                }
                tls_0.opt.changed = 1;
                return t;
            }
        }
        if (IsSigned(t->type) && OptTryNeg(next, t, 0))     // x % -c -> x % c
            return t;
        TupleType type = t->type;
        if (IsUnsigned(type) && next->kind == KIND_INT_CONST && IsPowerOfTwo(next->ival)) {
            t->opcode = MapOpcode(OPAND);               // x % 2^n -> x & (2^n - 1)
            next->ival = Tuple::FixIval(next->ival - 1, type);
            tls_0.opt.changed = 1;
            return t;
        }
        break;
    }

    case OPAND:
        if (src->opcode == OPSHR && !t->src->next->next) {      // (x >> 8) & 0xff -> the byte of x
            Tuple *load = OptExtractUnsigned(t, parent);
            if (load) {
                tls_0.opt.changed = 1;
                return load;
            }
        }
        // fall through

    case OPOR:
        // A constant operand says which bits of the other operands matter.
        for (src = t->src; src; src = src->next) {
            if (!IS_LEAF(src)) {
                for (Tuple *mask = t->src; mask; mask = mask->next) {
                    if (mask->kind == KIND_INT_CONST) {
                        OptPushCstMask(t, src, t->opcode == OPAND ? mask->Ival() : Tuple::FixIval(~mask->Ival(), t->type));
                    }
                }
            }
        }
        t = OptRotatePeep(parent, t, INTRIN_ROTL);
        t = OptRotatePeep(parent, t, INTRIN_ROTR);
        break;

    case OPXOR:
        for (; src; src = src->next) {
            if (src->kind == KIND_INT_CONST && !Tuple::CmpIval(src, -1) && t->src != src) {     // x ^ -1 -> ~x
                Tuple::RemoveSrc(t, src);
                Tuple *first = t->src;
                Tuple::UnlinkSrc(t, first);
                first = Tuple::MakeTmpUnary(OPNOT, t->type, first, 0, 0);
                if (!IS_LEAF(first)) {
                    Tuple::DetachInstrMemRefRegs(first);
                    first->mode = 2;
                }
                first->next = t->src;
                t->src = first;
                tls_0.opt.changed = 1;
                return OptPeeps(t, parent);
            }
        }
        break;

    case OPOVCHECK:                                     // a constant needs no check
        if ((src->kind == KIND_INT_CONST && !(src->operandFlags & 1)) || src->kind == KIND_FLOAT_CONST) {
            t = OptLiftSrc(t, parent);
            tls_0.opt.changed = 1;
            return t;
        }
        break;

    case OPCMP: {
        unsigned char relation = RelationOf(parent);
        if ((relation == CC_EQ || relation == CC_NE) && (src->kind == KIND_INT_CONST || next->kind == KIND_INT_CONST)) {
            Tuple *value = src;
            Tuple *constant = next;
            if (next->Kind() != KIND_INT_CONST) {
                value = next;
                constant = src;
            }
            if (value->opcode == OPAND) {
                __int64 bit = constant->ival;
                if (IsPowerOfTwo(bit)) {
                    for (Tuple *mask = value->src; mask; mask = mask->next) {
                        if (mask->kind == KIND_INT_CONST && mask->Ival() == bit) {    // (x & bit) == bit -> (x & bit) != 0
                            constant->ival = 0;
                            if (parent)
                                parent->relation = TupCCInverse[relation];
                            else {
                                if (tls_0.opt.pogo)
                                    PogoFixCBranch(tls_0.opt.statement, TupCCInverse[relation]);
                                SetCondition(TupCCInverse[relation]);
                            }
                            break;
                        }
                    }
                }
            }
        }
        // (compare ? yes : no) == constant -> compare, or its inverse
        Tuple *question = src;
        Tuple *constant = next;
        if (src->opcode != OPQUESTION) {
            question = next;
            constant = src;
        }
        if (question->opcode == OPQUESTION) {
            Tuple *compare = question->src;
            if (compare->opcode == OPCMP && constant->kind == KIND_INT_CONST) {
                unsigned char outer = RelationOf(parent);
                Tuple *no = compare->next->next;
                unsigned char result;
                if (outer == CC_EQ || outer == CC_NE) {
                    Tuple *yes = compare->next;
                    if (AreDifferentConsts(yes, no)
                        && FoldRelation(question, yes, no, constant, outer, result)) {
                        if (parent) {
                            Tuple *dst = compare->dst;
                            SET_DEFINITION(dst->Sym(), compare);
                            // The original reads the two leaves of the parent anew for each test and again for the call.
                            Tuple *first;
                            if (!IS_LEAF(parent->Src()->Next()) || !IS_LEAF(parent->Src()->Next()->Next())
                                || (first = parent->src, !MscIsQuestionable(parent->type, compare, first->next, first->Next()->Next(),
                                                                          TupCCInverse[result], 0, false)))
                                return t;
                        }
                        if (tls_0.opt.pogo && !parent)
                            PogoFixCBranch(tls_0.opt.statement, result);
                        Tuple::UnlinkSrc(question, compare);
                        if (parent) {
                            parent->relation = result;
                            Tuple::ReplaceSrc(parent, t, compare);
                        } else {
                            SetCondition(result);
                            Tuple::RemoveFromCondSetterList(tls_0.opt.statement, t);
                            Tuple::MakeCondSetterList(tls_0.opt.statement, compare);
                            Tuple::Free(t);
                        }
                        t = compare;
                    }
                }
            }
        }
        // A single widened to double and compared with a constant: compared in single when the constant allows it.
        src = t->src;
        next = src->next;
        if (t->opcode == OPCMP && src->type.bits == g_103e81f0.bits && next->kind == KIND_FLOAT_CONST
            && FPMOperationIsAllowed(FPM_NARROW_TREE)) {
            Tuple *holder = t;
            Tuple *paren, *convert;
            if (IS_REG(src) && src->sym->Definition())
                convert = paren = src->sym->Definition();
            else
                convert = paren = src;
            while (convert->opcode == OPPAREN) {
                holder = convert;
                convert = convert->src;
            }
            if (convert->opcode == OPCONVERT && convert->src->type.bits == g_103e81fc.bits
                && OptDoubleConstMakeSingle(next)) {
                for (; paren->opcode == OPPAREN; paren = paren->src)
                    OptRetypeOp(paren, g_103e81fc);
                OptLiftSrc(convert, holder);
                t->type = g_103e81fc;
                t->src->type = g_103e81fc;
                tls_0.opt.changed = 1;
                return t;
            }
        }
        break;
    }

    case OPQUESTION: {
        Tuple *result = OptSimpleQopPeeps(t, parent);
        if (!result)
            result = OptSingleBitQop(t, parent);
        if (result) {
            t = result;
            tls_0.opt.changed = 1;
        }
        break;
    }

    case OPCONVERT:
        // single(double tree op constant) -> tree op constant, in single
        if (tls_0.opt.wvm && t->type.bits == g_103e81fc.bits && src->type.bits == g_103e81f0.bits
            && (!parent || parent->opcode != OPPAREN) && FPMOperationIsAllowed(FPM_NARROW_TREE)) {
            Tuple *paren, *tree;
            if (IS_REG(src) && src->sym->Definition())
                tree = paren = src->sym->Definition();
            else
                tree = paren = src;
            while (tree->opcode == OPPAREN)
                tree = tree->src;
            if (tree->opcode >= OPADD && (tree->opcode <= OPMUL || tree->opcode == OPDIV)) {
                Tuple *left = tree->src;
                if (left->Next()->Kind() == KIND_FLOAT_CONST && (left->flags & 1) && left->opcode == OPCONVERT
                    && left->src->type.bits == g_103e81fc.bits && !left->next->next
                    && OptDoubleConstMakeSingle(left->next)) {
                    OptRetypeOp(tree, g_103e81fc);
                    OptLiftSrc(tree->src, tree);
                    src->type = g_103e81fc;
                    for (; paren->opcode == OPPAREN; paren = paren->src)
                        OptRetypeOp(paren, g_103e81fc);
                    t = OptLiftSrc(t, parent);
                    tls_0.opt.changed = 1;
                    return t;
                }
            }
        }
        while (src->opcode == OPCONVERT && CanSkipConvert(t, src)) {
            src = OptLiftSrc(src, t);
            tls_0.opt.changed = 1;
        }
        if (t->type.bits == src->type.bits) {
            t = OptLiftSrc(t, parent);
            tls_0.opt.changed = 1;
        }
        break;
    }
    return t;
}
