// build: ltcg
// Global optimisation: turning a scalar conversion or move into the packed operation on the whole XMM register, when
// the upper lanes of its source are known to be zero (lglobopt.obj).
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV {
    BitWord *words;
    int pool : 8;
    unsigned bitCount : 24;
};
class TupleType;
struct tagSYM;

enum TyBaseType { TyBase0 };
enum TyFEAlign { TyFEAlign0 };

class TupleType {
public:
    unsigned bits;                                     // 12 bits of size, 5 bits of base type, the alignment
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &o) : bits(o.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align = TyFEAlign0) { Init(base, size, align); }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline TyBaseType Base() const { return (TyBaseType)((bits >> 12) & 0x1f); }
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

struct tagSYM {
    TupleType type;                                    // 0x00
    char pad_4[8];
    tagSYM *fullReg;                                   // +0xc
    tagSYM *nextPart;                                  // +0x10
    char pad_14[0xc];
    unsigned regNumber;                                // +0x20
    unsigned size;                                     // +0x24, in bits
    unsigned offset;                                   // +0x28, in bits
    char pad_2c[0x38];
};

extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const TupleType g_103fa2b8;                     // a whole XMM register
extern const TupleType g_103fa2bc;                     // one of 8 bytes: two floats or a double
extern const TupleType g_103fa2c0;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
unsigned long __fastcall MapOpcode(unsigned long);

struct ThreadState {
    char field_140[0xeaf8];
    int tracksVolatile;                                // 0xec38
    char field_ec3c[0x27b8];
    tagSYM *registers;                                 // 0x113f4, by number
};
extern __declspec(thread) ThreadState tls_140;

// The bodies of three callees, as in src/bitvect/operations.cpp, src/tupleType/init.cpp and src/misc/subq_1006d040.cpp.
// The link sees from them that they write no memory of the caller's and which argument is not used.
__declspec(noinline) unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

static __forceinline tagSYM *Entry(unsigned long number) { tagSYM *regs = tls_140.registers; return &regs[number]; }
static __forceinline tagSYM *Full(tagSYM *s) { __assume(s != 0); return s->fullReg; }

__declspec(noinline) tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int flag)
{
    tagSYM *part = sym->fullReg;
    unsigned long r = Full(sym)->regNumber;
    if (Entry(r)->type.bits == g_103e8184.bits || Entry(r)->type.bits == g_103e8188.bits ||
        Entry(r)->type.bits == g_103e818c.bits ||
        (Entry(r)->type.Base() == 0xc && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xd && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xe && Entry(r)->type.Size() <= 0x10)) {
        if (!flag && sym->size > 0x80)
            return sym;
        if (sym->offset < 0x80) {
            for (; part; part = part->nextPart)
                if (part->size == 0x80 && !part->offset)
                    break;
        }
    }
    return part;
}

enum { NoOpcode = 0x4f6 };

// The __assume, as an assertion becomes in a release build, keeps the reads of the number apart (docs/codegen.md).
static __forceinline tagSYM *RegOf(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

// An operand that is one of the XMM or YMM registers.
#define IS_XMM(x) ((x)->kind == 1 && ((RegOf(x)->regNumber >= 0x70 && RegOf(x)->regNumber <= 0x7f) || \
                                      (RegOf(x)->regNumber >= 0x90 && RegOf(x)->regNumber <= 0x15f)))

// The same test, spelled with 0x7f asked before 0x70. That order is only for the bytes: the original has it in the first
// five tests, probably from its profile, and forcing a profile here also moves blocks to the cold part.
#define IS_XMM_FREQUENT(x) ((x)->kind == 1 && (!(RegOf(x)->regNumber > 0x7f || RegOf(x)->regNumber < 0x70) || \
                                               (RegOf(x)->regNumber >= 0x90 && RegOf(x)->regNumber <= 0x15f)))

static __forceinline tagSYM *Registers() { tagSYM *table = tls_140.registers; __assume(table != 0); return table; }
static __forceinline unsigned FullNumber(tagSYM *reg) { __assume(reg != 0); return reg->fullReg->regNumber; }

static __forceinline unsigned XmmIndex(tagSYM *reg)
{
    return FullNumber(MscGetCorrespondingXMMRegister(reg, 0)) - FullNumber(&Registers()[0x90]);
}

// The whole XMM register that the leaf's register belongs to, with the given type.
static __forceinline Tuple *WholeReg(Tuple *leaf, TupleType type)
{
    return Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(leaf->reg, 0)->regNumber, type);
}

// Four bits for each register: whether its 32-bit lane is known to be zero.
// @ 0x1019e9e0 forced 0,1,3,4,5,6,7,8,9,10,11,62,63,65,66,67,69,70,71,73,74,75,76,51,102,103,104,105,109,110,111,115,116,117,119,120,121,77,81,82,83,85,114,2~,106,107,86,87,89,90,91,92,93,94,95,97,98,100,101,68,118,78,80,84,99,108,79/12,13,14,52,53,54,55,56,57,58,59,60,61,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,64~,72~,88~,96~,112,113; cse L9#3 off; cse L10#8 off; swap 280; reg _t$1#1 edx; reg t1333 edx; reg t1334 ecx; reg t1335 ecx; reg t1422#1 ecx; reg _table$1 ecx; reg t1338 ecx; order 0 13 < 11
int __fastcall LgoCheckNConvertToPackedOperation(Tuple *t, tagBV *zero, tagBV *written, tagBV *writtenScalar,
                                                 Tuple **volatileOut)
{
    unsigned long load = NoOpcode;
    unsigned long packed = NoOpcode;
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    unsigned dstReg = XmmIndex(dst->reg);
    unsigned srcReg;

    if (IS_XMM_FREQUENT(src))
        srcReg = XmmIndex(src->reg);

    switch (t->opcode) {
    case 0x68:
    case 0x417:
        if (IS_XMM_FREQUENT(src) && !FbvTestBit(zero, srcReg * 4 + 1))
            return 0;
        if (!IS_XMM_FREQUENT(src))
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
        if (IS_XMM_FREQUENT(src) && (!FbvTestBit(zero, srcReg * 4 + 3) || !FbvTestBit(zero, srcReg * 4 + 2)))
            return 0;
        if (!IS_XMM_FREQUENT(src))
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
        if (tls_140.tracksVolatile && Tuple::HasVolatileSrc(loaded)) {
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

// Another caller asks for the whole register, as elsewhere in c2: without one the link takes the flag for a constant.
tagSYM *__fastcall WholeRegisterOf(tagSYM *sym) { return MscGetCorrespondingXMMRegister(sym, 1); }
