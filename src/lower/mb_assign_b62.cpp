// build: ltcg
// Lowering: an assignment of a block of memory (lower.obj). It becomes a pair of moves through an xmm register,
// an intrinsic with the alignments and the symbol sets of the two operands, or a block-move tuple.
//
// Built as the original was, by the link: the calls leave out what the callees do not read, and count on the
// registers they leave alone. The callees where that matters have stand-ins below.

enum TyBaseType { };
enum TyFEAlign { };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool IsVector() const
    {
        return (BaseType() == 0xc && Size() <= 16) || (BaseType() == 0xd && Size() <= 16) ||
               (BaseType() == 0xe && Size() <= 16);
    }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYMBOL;
class Tuple;

// A symbol or a register: the type word, its base (the parent register), the next symbol of
// the same register, and for a register its number, size in bits and offset in bits.
struct tagSYM {
    unsigned type;                                      // 0x00
    tagSYMBOL *field_4;                                  // 0x04
    unsigned char field_8;                              // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    union { tagSYM *base; tagSYM *field_c; };            // 0x0c
    union { tagSYM *next; tagSYM *field_10; };           // 0x10
    tagSYM *field_14;                                   // 0x14
    Tuple *field_18;                                    // 0x18
    tagSYM *field_1c;                                   // 0x1c
    int reg;                                            // 0x20
    int size;                                           // 0x24
    int offset;                                         // 0x28
    char field_2c[4];                                   // 0x2c
    unsigned char field_30;                             // 0x30
    char field_31[0xb];                                 // 0x31
    unsigned char field_3c;                             // 0x3c
    char field_3d[3];                                   // 0x3d
    unsigned char field_40;                             // 0x40
    unsigned char field_41;                             // 0x41
    unsigned char field_42;                             // 0x42
    char field_43[0x21];                                // 0x43
};

// The user symbol a register stands for: the alignment it needs is at 0x40.
struct tagSYMBOL {
    char field_0[0x40];
    unsigned char field_40;                             // 0x40
    unsigned char field_41;                             // 0x41
    unsigned char field_42;                             // 0x42
    char field_43[0x12];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char field_3c;
    char field_3d[3];
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall ChangeToSym(Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall SetKind(Tuple *t, unsigned char kind);
    static void __fastcall ChangeMbOpToOp(Tuple *t, unsigned long op);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeMultiSrc(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          Tuple *c, Tuple *d, Tuple *e,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeSymSet(unsigned n);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static void __fastcall Remove(Tuple *t, int how);
};

// An option of the compiler, declared as its public name says.
template <class T, class Validate> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

enum tagMEMPOOL { };

extern TupleType g_103fa7a8, g_103fa7bc, g_103fa7d4;

// The compiler's per-thread state: the type of an address, a flag that asks for the intrinsic, and whether the
// function uses xmm registers.
__declspec(thread) unsigned char tls_0[0x11a00];
static __forceinline TupleType &AddressType() { return *(TupleType *)(tls_0 + 0xdca0); }
static __forceinline int &Flag_dcf4() { return *(int *)(tls_0 + 0xdcf4); }
static __forceinline int &UsesXmm() { return *(int *)(tls_0 + 0x116ac); }

unsigned long __fastcall MapOpcode(unsigned long op);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
int __fastcall LoTrulySmallMB(Tuple *t);
int __fastcall LoIsXmmMbMove(Tuple *t);
Tuple *__fastcall LoMapAddr(Tuple *t);
unsigned __fastcall LoGetCorrectOprAlignment(Tuple *t, unsigned a, unsigned b);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall SymSetAddrTaken(tagSYM *sym);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall ItfAddPasForTmpVar(tagSYM *sym);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int n);
tagSYMBOL *__fastcall newname(unsigned a, long b, unsigned short c, tagMEMPOOL d, int e,
                              unsigned long f);
tagSYMBOL *__fastcall newname_mustalign(unsigned a, long b, unsigned short c, tagMEMPOOL d,
                                        int e, unsigned long f, unsigned char g);
Tuple *__fastcall CgiLowerIntrin(Tuple *t);

// Stand-ins for callees: which arguments they read and which registers they change is what the link looks at.
__declspec(noinline) void __fastcall SymSetAddrTaken(tagSYM *sym)
{
    for (sym = sym->base; sym; sym = sym->next)
        sym->field_b |= 1;
}

__declspec(noinline) Tuple *__fastcall Tuple::MakeMultiSrc(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                                           Tuple *c, Tuple *d, Tuple *e,
                                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *t = MakeUnary(opcode, type, a, b, InsertBefore, where);
    AppendSrc(t, c);
    return t;
}

__declspec(noinline) Tuple *__fastcall Tuple::MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                                            Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *t = MakeUnary(0x553, type, a, b, insert, where);
    t->field_22 = n;
    AppendSrc(t, c);
    AppendSrc(t, d);
    AppendSrc(t, e);
    return t;
}

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int how)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    SetKind(t, 0);
}

// Pass on what they are given, so that the link keeps those arguments.
Tuple *PassMultiSrc(unsigned long op, TupleType type, Tuple **p, void (__fastcall *insert)(Tuple *, Tuple *))
{
    return Tuple::MakeMultiSrc(op, type, p[0], p[1], p[2], p[3], p[4], insert, p[5]);
}
Tuple *PassIntrinsic(unsigned long op, TupleType type, Tuple **p, unsigned short n,
                     void (__fastcall *insert)(Tuple *, Tuple *))
{
    return Tuple::MakeIntrinsic(op, type, p[0], p[1], p[2], p[3], p[4], n, insert, p[5]);
}

// Whether an operand names a symbol (kinds 1 and 2) or a place in memory (5 and 6). The mask in a local, returned by
// value, keeps the original's `and` (docs/codegen.md).
static __forceinline int IsSymOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsMemOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// How c2 numbers an alignment: the position of its highest bit, counted from 1.
static __forceinline unsigned AlignmentCode()
{
    unsigned code = 0;
    unsigned bytes = 4;
    while (bytes) {
        code++;
        bytes >>= 1;
    }
    return code;
}

// Whether an operand is a register that belongs to a symbol of kind 1.
static __forceinline int IsFixedRegister(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->field_8 == 1;
}

// Whether an operand says how it is aligned, in c2's numbering plus one; 0xff is unknown.
static __forceinline bool HasAlign(Tuple *t, unsigned char &align)
{
    if (IsMemOperand(t))
        align = t->field_3c;
    else if (t->sym->field_b & 0x10)
        align = t->sym->field_30;
    else
        return false;
    return true;
}

// A user variable to take the place of the temporary an operand names, aligned as the value's other operand.
static __forceinline tagSYM *MakeUserVarFor(Tuple *t, Tuple *other)
{
    unsigned char align;
    tagSYMBOL *name;
    if (HasAlign(other, align) && align != 0xff && align > (unsigned char)(AlignmentCode() + 1))
        name = newname_mustalign(6, t->type.Size(), 0xfff, (tagMEMPOOL)0xfff, 1, 0xfff, align);
    else
        name = newname(6, t->type.Size(), 1, (tagMEMPOOL)0, 1, 0);
    tagSYM *user = SymMakeUserVar(name);
    user->field_9 |= 2;
    ItfAddPasForTmpVar(user);
    return user;
}

static __forceinline void SetOperandSym(Tuple *t, tagSYM *sym)
{
    t->sym = sym;
    if (t->kind == 1)
        Tuple::ChangeToSym(t);
}

// The symbol set an operand reads or writes. Its symbol has its address taken now.
static __forceinline int OperandPas(Tuple *t)
{
    int pas;
    if (IsSymOperand(t)) {
        pas = SSGetPASIndex(t->sym->base->field_4);
        SymSetAddrTaken(t->sym);
        if (!pas)
            pas = 1;
    } else {
        pas = t->field_28;
    }
    return pas;
}

// @ 0x10045f80 forced 0,3,16,17,32,51,62,63,64,1,2,52,53,54,57,60,61,33,56,4,7,8,10,11,14,15,58,59,9,12,13,55/5,6,18,19,20,21,22,23,24,25,26,27,28,29,30,31,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50; reg s1574 edx; reg t1261 edi; reg _srcAlignArg$1 ebx; slot _user$1$3702 -8; slot _user$1$3709 -8
Tuple *__fastcall LoMBAssign(Tuple *t)
{
    Tuple *dst = t->dst;
    if (LoTrulySmallMB(t)) {
        Tuple::ChangeMbOpToOp(t, 0x13b);
        return t;
    }

    int xmm = LoIsXmmMbMove(t);
    if (xmm) {
        TupleType type = g_103fa7d4;
        Tuple::SetKind(t, 0xc);
        unsigned long opcode = MapOpcode((xmm != 1) + 0x142);
        Tuple *src = t->src;
        t->opcode = opcode;
        t->type = type;
        if (!IsFixedRegister(src)) {
            tagSYM *sym;
            if (IsSymOperand(src) && (sym = src->sym)->field_18) {
                sym->field_18 = 0;
                *(TupleType *)&sym->type = type;
                src->type = type;
            } else {
                Tuple::ChangeLeafType(src, type);
            }
        }
        dst = t->dst;
        if (!IsFixedRegister(dst))
            Tuple::ChangeLeafType(dst, type);
        UsesXmm() = 1;
        return t;
    }

    // A temporary that is the destination or the source becomes a user variable, wherever it is named.
    if (IsSymOperand(dst)) {
        tagSYM *old = dst->sym;
        if (old->field_8 == 3) {
            tagSYM *user = MakeUserVarFor(dst, t->src);
            SetOperandSym(dst, user);
            Tuple *use;
            Tuple::FindUseSym(t, old, &use);
            SetOperandSym(use, user);
        }
    }

    Tuple *src = t->src;
    if (IsSymOperand(src)) {
        tagSYM *old = src->sym;
        if (old->field_8 == 3) {
            if (!old->field_18)
                SymPromoteTmpvar(old, 1);
            if (old->field_8 == 3) {
                tagSYM *user = MakeUserVarFor(src, src->sym->field_18->src);
                SetOperandSym(src, user);
                SetOperandSym(Tuple::FindDstSym(old->field_18, old), user);
            }
        }
    }

    Tuple *size = Tuple::MakeIntConst(g_103fa7bc, t->type.Size());
    if (!Flag_dcf4() || FWvmSafe.value) {
        Tuple *dstAddr = LoMapAddr(dst);
        Tuple *srcAddr = LoMapAddr(src);
        Tuple *result = Tuple::MakeMultiSrc(0x20c, g_103fa7a8, dstAddr, srcAddr, size, 0, 0, 0, t);
        Tuple::Remove(t, 0);
        return result;
    }
    int dstPas = OperandPas(dst);
    int srcPas = OperandPas(src);
    unsigned dstAlign = LoGetCorrectOprAlignment(dst, 16, 16);
    unsigned srcAlign = LoGetCorrectOprAlignment(src, 16, 16);
    Tuple *dstAddr = LoMapAddr(dst);
    Tuple *srcAddr = LoMapAddr(src);
    Tuple *dstTmp = LoMakeTmpVarReg(AddressType());
    Tuple *srcTmp = LoMakeTmpVarReg(AddressType());
    Tuple *dstDef = Tuple::MakeUnary(LoMOVorLEA(dstAddr), AddressType(), dstTmp, dstAddr, Tuple::InsertBefore, t);
    Tuple *srcDef = Tuple::MakeUnary(LoMOVorLEA(srcAddr), AddressType(), srcTmp, srcAddr, Tuple::InsertBefore, t);
    Tuple *dstArg = Tuple::MakeTmpUnary(0x50d, AddressType(), dstTmp, Tuple::InsertBefore, t);
    Tuple *srcArg = Tuple::MakeTmpUnary(0x50d, AddressType(), srcTmp, Tuple::InsertBefore, t);
    dstArg->src->sym->field_18 = dstDef;
    srcArg->src->sym->field_18 = srcDef;
    Tuple *sizeArg = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, size, Tuple::InsertBefore, t);
    Tuple *dstAlignArg = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, Tuple::MakeIntConst(g_103fa7bc, dstAlign),
                                             Tuple::InsertBefore, t);
    Tuple *srcAlignArg = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, Tuple::MakeIntConst(g_103fa7bc, srcAlign),
                                             Tuple::InsertBefore, t);
    Tuple *call = Tuple::MakeIntrinsic(0x553, g_103fa7bc, 0, dstArg->dst, srcArg->dst, sizeArg->dst,
                                       dstAlignArg->dst, 0xac, Tuple::InsertBefore, t);
    Tuple::AppendSrc(call, srcAlignArg->dst);
    Tuple::AppendDst(call, Tuple::MakeSymSet(dstPas));
    Tuple::AppendSrc(call, Tuple::MakeSymSet(srcPas));
    Tuple *result = CgiLowerIntrin(call);
    Tuple::Remove(t, 0);
    return result;
}
