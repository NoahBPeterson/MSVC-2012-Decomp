// Global optimisation: turning a scalar conversion or move into the packed operation on the whole XMM register, when
// the upper lanes of its source are known to be zero (lglobopt.obj).
struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *fullReg;                                   // +0xc
    char pad_10[0x10];
    unsigned regNumber;                                // +0x20
};

enum TyBaseType { TyBase0 };
enum TyFEAlign { TyFEAlign0 };

class TupleType {
public:
    unsigned bits;                                     // 12 bits of size, 5 bits of base type, the alignment
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align = TyFEAlign0) { Init(base, size, align); }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TyBaseType Base() const { return (TyBaseType)((bits >> 12) & 0x1f); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    unsigned opcode;                                       // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    int field_1c;                                      // 0x1c
    unsigned short line, field_22;                     // 0x20
    int field_24;                                      // 0x24
    tagSYM *reg;                                       // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall InsertSrc2(Tuple *, Tuple *);
    static Tuple *__fastcall UseLeaf(Tuple *);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static int __fastcall HasVolatileSrc(Tuple *);
    static Tuple *__fastcall Volatilize(Tuple *, int);
    static void __fastcall RemoveVolatilePASes(Tuple *, int);
};

extern const TupleType g_103fa2b8;                     // a whole XMM register
extern const TupleType g_103fa2bc;                     // one of 8 bytes: two floats or a double
extern const TupleType g_103fa2c0;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
unsigned long __fastcall MapOpcode(unsigned long);

struct RegBaseInner {
    char pad_0[0x20];
    unsigned baseReg;                                  // +0x20
};
struct RegBaseOuter {
    char pad_0[0x384c];
    RegBaseInner *inner;                               // +0x384c
};
extern __declspec(thread) RegBaseOuter *tls_113f4;
extern __declspec(thread) int tls_ec38;                // whether volatile accesses are tracked

enum { NoOpcode = 0x4f6 };

// The __assume, as an assertion becomes in a release build, keeps the reads of the number apart (docs/codegen.md).
static __forceinline tagSYM *RegOf(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

// An operand that is one of the XMM or YMM registers.
#define IS_XMM(x) (x##Kind == 1 && ((RegOf(x)->regNumber >= 0x70 && RegOf(x)->regNumber <= 0x7f) || \
                                      (RegOf(x)->regNumber >= 0x90 && RegOf(x)->regNumber <= 0x15f)))

static __forceinline unsigned XmmIndex(tagSYM *reg)
{
    return MscGetCorrespondingXMMRegister(reg, 0)->fullReg->regNumber - tls_113f4->inner->baseReg;
}

// The whole XMM register that the leaf's register belongs to, with the given type.
static __forceinline Tuple *WholeReg(Tuple *leaf, TupleType type)
{
    return Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(leaf->reg, 0)->regNumber, type);
}

// Four bits for each register: whether its 32-bit lane is known to be zero.
// @ 0x1019e9e0 open 89%
int __fastcall LgoCheckNConvertToPackedOperation(Tuple *t, tagBV *zero, tagBV *written, tagBV *writtenScalar,
                                                 Tuple **volatileOut)
{
    unsigned long load = NoOpcode;
    unsigned long packed = NoOpcode;
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    unsigned dstReg = XmmIndex(dst->reg);
    unsigned srcReg;
    unsigned char srcKind = src->kind;

    if (IS_XMM(src))
        srcReg = XmmIndex(src->reg);

    switch (t->opcode) {
    case 0x68:
    case 0x417:
        if (IS_XMM(src) && !FbvTestBit(zero, srcReg * 4 + 1))
            return 0;
        if (!IS_XMM(src))
            load = 0x159;
        packed = 0x62;
        FbvSetBit(written, dstReg * 4 + 3);
        FbvSetBit(written, dstReg * 4 + 2);
        break;

    case 0x66:
    case 0x67:
    case 0x415:
    case 0x416:
        if (src->type.Size() == 8) {
            TupleType type = dst->type.Size() == 8 ? g_103fa2bc : g_103fa2b8;
            Tuple *reg = WholeReg(dst, type);
            Tuple::MakeBinary(0x2b7, type, reg, reg, reg, Tuple::InsertBefore, t);
            Tuple::InsertSrc2(t, Tuple::UseLeaf(reg));
        } else {
            load = 0x13e;
            packed = dst->type.Size() == 8 ? 0x5a : 0x5b;
        }
        if (dst->type.Size() == 8) {
            FbvSetBit(written, dstReg * 4 + 3);
            FbvSetBit(written, dstReg * 4 + 2);
        } else {
            FbvSetBit(written, dstReg * 4 + 3);
            FbvSetBit(written, dstReg * 4 + 2);
            FbvSetBit(written, dstReg * 4 + 1);
        }
        break;

    case 0x65:
    case 0x414:
        if (IS_XMM(src) && (!FbvTestBit(zero, srcReg * 4 + 3) || !FbvTestBit(zero, srcReg * 4 + 2)))
            return 0;
        if (!IS_XMM(src))
            load = 0x154;
        packed = 0x5e;
        FbvSetBit(written, dstReg * 4 + 3);
        FbvSetBit(written, dstReg * 4 + 2);
        FbvSetBit(written, dstReg * 4 + 1);
        break;

    case 0x202:
    case 0x219:
    case 0x418:
    case 0x419:
        if (!IS_XMM(src))
            load = 0x159;
        packed = t->opcode == 0x202 || t->opcode == 0x418 ? 0x201 : 0x218;
        FbvSetBit(writtenScalar, dstReg * 4 + 3);
        FbvSetBit(writtenScalar, dstReg * 4 + 2);
        FbvSetBit(writtenScalar, dstReg * 4 + 1);
        break;

    case 0x296:
    case 0x41a:
        if (IS_XMM(src) && (!FbvTestBit(zero, srcReg * 4 + 3) || !FbvTestBit(zero, srcReg * 4 + 2)))
            return 0;
        if (!IS_XMM(src))
            load = 0x154;
        packed = 0x294;
        FbvSetBit(written, dstReg * 4 + 3);
        FbvSetBit(written, dstReg * 4 + 2);
        break;

    case 0x297:
    case 0x41b:
        if (IS_XMM(src) && (!FbvTestBit(zero, srcReg * 4 + 3) || !FbvTestBit(zero, srcReg * 4 + 2)
                              || !FbvTestBit(zero, srcReg * 4 + 1)))
            return 0;
        if (!IS_XMM(src))
            load = 0x159;
        packed = 0x295;
        FbvSetBit(written, dstReg * 4 + 3);
        FbvSetBit(written, dstReg * 4 + 2);
        FbvSetBit(written, dstReg * 4 + 1);
        break;

    default:
        __assume(0);
    }

    if (load != NoOpcode) {
        // The packed form reads 16 bytes of memory, so the operand is loaded into the register first.
        TupleType type;
        switch (load) {
        case 0x13e: type = g_103fa2c0; break;
        case 0x154: type = g_103fa2bc; break;
        default:    type = g_103fa2b8; break;
        }
        Tuple *reg = WholeReg(dst, type);
        Tuple *loaded = Tuple::MakeUnary(load, TupleType(type.Base(), src->type.Size()), reg, src,
                                         Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, src, WholeReg(dst, src->type));
        if (tls_ec38 && Tuple::HasVolatileSrc(loaded)) {
            Tuple::Volatilize(loaded, 0);
            Tuple::RemoveVolatilePASes(t, 0);
            if (volatileOut)
                *volatileOut = 0;
        }
    }

    if (packed == NoOpcode)
        return 0;

    t->opcode = MapOpcode(packed);
    if (dst->type.Size() != 0x10)
        Tuple::ReplaceDst(t, dst, WholeReg(dst, dst->type.Size() == 8 ? g_103fa2bc : g_103fa2b8));
    return 1;
}
