// Lowering: loading an argument into a register, and the memory-barrier and block-assign
// forms of an instruction (lower.obj).
//
// tls_113f4 is the compiler's file of register symbols, 0x64 bytes each. g_100068d8,
// g_100068e8 and g_100068f8 map an argument number to the register class used for a general,
// a floating-point and a vector argument.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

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
    static Tuple *__fastcall ChangeMbOpToOp(Tuple *t, unsigned long op);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeMultiSrc(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          Tuple *c, Tuple *d, Tuple *e,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeSymSet(unsigned n);
    static void __fastcall Remove(Tuple *t, int how);
};

extern int g_100068d8[];
extern int g_100068e8[];
extern int g_100068f8[];
extern TupleType g_103fa7c0;
extern TupleType g_103e7370, g_103e736c, g_103e7368;
extern unsigned g_103ea52c;
extern unsigned Vex_Opcodes[];
extern __declspec(thread) tagSYM *tls_113f4;

struct VexState {
    char field_0[0x364];
    unsigned char field_364;
    char field_365[0x394 - 0x365];
    unsigned field_394;
};
struct AlignState {
    char field_0[0xe8];
    unsigned field_e8;
};
struct ThreadState {
    char field_0[0x850];
    VexState *field_850;                                // 0x850
    char field_854[0xdca0 - 0x854];
    TupleType field_dca0;                               // 0xdca0
    char field_dca4[0xdccc - 0xdca4];
    AlignState *field_dccc;                             // 0xdccc
    char field_dd0[0xdcf4 - 0xdd0];
    int field_dcf4;                                     // 0xdcf4
    char field_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;                                     // 0xdd08
    char field_dd0c[0x116ac - 0xdd0c];
    int field_116ac;                                    // 0x116ac
};
extern __declspec(thread) ThreadState tls_thread;

tagSYM *__fastcall SymMakeTmpVar(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);

// The body of RegGetSubReg, for the places where the original compiler inlined it.
static __forceinline tagSYM *SubReg(tagSYM *sym, int size, int offset)
{
    const unsigned baseMask = 0x1f000;
    if ((sym->type == g_103ea52c ||
         ((sym->type & baseMask) == 0xd000 && (unsigned short)(sym->type & 0xfff) <= 16)) &&
        size <= 32)
        sym = &tls_113f4[sym->reg + 16];
    for (tagSYM *sub = sym->base; ; sub = sub->next)
        if (size == sub->size && offset == sub->offset && !((sub->type ^ sym->type) & baseMask))
            return sub;
}
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall LoConvert(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);

// The option /safe for the x64 virtual machine, as its public name declares it.
template <class T, class Validate> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
void __fastcall SsrChangeAlignment(tagSYMBOL *sym, unsigned char align);

// The compiler's per-thread state: whether vector registers may be used at all, the current
// function's flags, the target's features and the option that keeps block moves out of them.
struct TargetInfo {
    char field_0[0x394];
    unsigned field_394;
};
struct FunctionFlags {
    char field_0[0xe8];
    unsigned field_e8;
};
extern __declspec(thread) TargetInfo *tls_850;
extern __declspec(thread) FunctionFlags *tls_dccc;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;

// How c2 numbers an alignment: the position of its highest bit, counted from 1.
static __forceinline unsigned AlignmentCode()
{
    unsigned code = 0;
    unsigned bytes = 8;
    while (bytes) {
        code++;
        bytes >>= 1;
    }
    return code;
}

static __forceinline bool IsAligned16(unsigned char align)
{
    return align == (unsigned char)(AlignmentCode() + 1);
}

static __forceinline bool IsAlignedOperand(Tuple *t)
{
    unsigned char align = t->field_3c;
    _ReadWriteBarrier();        // the load comes before the loop
    return align == (unsigned char)(AlignmentCode() + 1);
}

// The operand kinds a symbol operand can have, in the order the original tests them.
static __forceinline bool IsSymbolOperandKind(unsigned char kind)
{
    return kind == 4 || kind == 3 || kind == 5 || kind == 6;
}

// Whether the user symbol already has an alignment, and it is not 16 bytes.
static __forceinline bool HasOtherAlignment(tagSYMBOL *user)
{
    return (user->field_42 & 0x20) && (1ui64 << (user->field_40 >> 4)) != 0x10;
}

// Give the symbol behind a register the alignment it needs, and mark the register and its
// sub-symbols as aligned.
static __forceinline void AlignSymbol(tagSYM *sym, tagSYMBOL *user)
{
    SsrChangeAlignment(user, (unsigned char)AlignmentCode());
    tls_dccc->field_e8 |= 8;
    user->field_42 |= 0x20;
    do {
        sym->field_b |= 0x10;
        sym = sym->field_10;
    } while (sym);
}

// @ 0x100464e0 forced 0,3,4,5,7,11,12,13,14,15,16,18,28,29,30,31,49,50,51,53,54,85,86,89,90,93,97,98,100,101,102,8,9,10,2,32,33,38,39,87,88,96,55,59,63,64,65,66,67,76,77,80,81,82,83,84,17,34,35,36,37,52~,68,71,72,73,74,75,94,99/1,6,19,20,21,22,23,24,25,26,27,40,41,42,43,44,45,46,47,48,56,57,58,60,61,62,69,70,78,79,91,92,95; reg t1006 esi; reg t1020#1 eax; reg t935 edx; reg t975 esi; reg _t$1#3 eax
int __fastcall LoIsXmmMbMove(Tuple *t)
{
    if (t->type.BaseType() != 6 && t->type.BaseType() != 7)
        return 0;
    if (t->type.Size() != 0x10)
        return 0;
    if ((1 << t->dst->kind) & 6) {
        if (t->dst->sym->field_18 && Tuple::FindUse(t, 0)->opcode == 0x577)
            return 0;
    }

    // The order of the zeros, and the casts of the kind below (they keep the compiler from sharing
    // the shift with dstKind and srcKind), are what the original's code shows.
    int dstAligned = 0, srcAligned = 0, srcVector = 0, dstVector = 0;

    Tuple *dst = t->dst;
    unsigned dstKind = 1u << dst->kind;
    if (dstKind & 0x60) {
        dstAligned = IsAlignedOperand(dst);
    } else if (dstKind & 0xc) {
        dstAligned = (dst->sym->field_b & 0x10) && IsAligned16(dst->sym->field_30);
    } else if (((1 << (signed char)dst->kind) & 6) && dst->sym->field_8 == 3 && dst->type.IsVector()) {
        dstVector = 1;
    }

    Tuple *src = t->src;
    unsigned srcKind = 1u << src->kind;
    if (srcKind & 0x60) {
        srcAligned = IsAlignedOperand(src);
    } else if (srcKind & 0xc) {
        srcAligned = (src->sym->field_b & 0x10) && IsAligned16(src->sym->field_30);
    } else if (((1 << (signed char)src->kind) & 6) && src->sym->field_8 == 3 && src->type.IsVector()) {
        srcVector = 1;
    }

    if (tls_dcf4 && !FWvmSafe.value && !(srcAligned && dstAligned) && (dstKind & 0xc) && (srcKind & 0xc)) {
        tagSYM *d = t->dst->sym;
        if (IsSymbolOperandKind(d->field_8)) {
            tagSYM *s = src->sym;
            if (IsSymbolOperandKind(s->field_8) && d->field_c == d && s->field_c == s && d->field_4 &&
                s->field_4) {
                // The original reads the user symbols again from here on.
                _ReadWriteBarrier();
                bool ok = true;
                if (!dstAligned) {
                    tagSYMBOL *user = d->field_4;
                    if (HasOtherAlignment(user)) {
                        ok = false;
                    } else {
                        AlignSymbol(d, user);
                        dstAligned = 1;
                    }
                }
                if (ok && !srcAligned) {
                    tagSYM *sym = t->src->sym;
                    tagSYMBOL *user = sym->field_4;
                    if (!HasOtherAlignment(user)) {
                        AlignSymbol(sym, user);
                        srcAligned = 1;
                    }
                }
            }
        }
    }

    if (srcAligned && dstAligned)
        return 1;
    // 1: aligned moves will do; 2: the unaligned forms are needed.
    if (dstVector ? (srcVector || srcAligned) : (srcVector && dstAligned))
        return 1;
    if (dstVector || srcVector)
        return 2;
    if (!(tls_850->field_394 & 0x10000000) && !tls_dd08)
        return 2;
    return 0;
}
extern TupleType g_103fa7a8, g_103fa7bc, g_103fa7d4;

enum tagMEMPOOL { };

int __fastcall LoTrulySmallMB(Tuple *t);
Tuple *__fastcall LoMapAddr(Tuple *t);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
unsigned __fastcall LoGetCorrectOprAlignment(Tuple *t, unsigned a, unsigned b);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall SymSetAddrTaken(tagSYM *sym);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall ItfAddPasForTmpVar(tagSYM *sym);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int n);
tagSYMBOL *__fastcall newname(unsigned a, unsigned long b, unsigned short c, tagMEMPOOL d, int e,
                              unsigned long f);
tagSYMBOL *__fastcall newname_mustalign(unsigned a, unsigned long b, unsigned short c, tagMEMPOOL d,
                                        int e, unsigned long f, unsigned char g);
Tuple *__fastcall CgiLowerIntrin(Tuple *t);

// The alignment the operand of a memory-barrier assignment gets: the operand kind's own
// alignment code when it has one, else the symbol's.
static __forceinline unsigned char OperandAlign(Tuple *op)
{
    unsigned char align;
    if ((1 << op->kind) & 0x60)
        align = op->field_3c;
    else if (op->sym->field_b & 0x10)
        align = op->sym->field_30;
    else
        return 0xff;
    return align;
}

// @ 0x10045f80 open 84% other: the main lowering paths are reconstructed; the cold temporary-renaming paths are approximations, and registers differ throughout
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
        t->opcode = (int)MapOpcode((xmm != 1) + 0x142);
        t->type = type;
        Tuple *src = t->src;
        if (!(src->kind == 1 && src->field_28 && ((Tuple *)src->field_28)->opcode == 1)) {
            if (((1 << src->kind) & 6) && src->sym->field_18) {
                src->sym->field_18 = 0;
                src->sym->type = type.bits;
                src->type = type;
            } else {
                Tuple::ChangeLeafType(src, type);
            }
        }
        Tuple *d = t->dst;
        if (!(d->kind == 1 && d->field_28 && ((Tuple *)d->field_28)->opcode == 1))
            Tuple::ChangeLeafType(d, type);
        tls_thread.field_116ac = 1;
        return t;
    }

    // A destination or source that is a temporary with a PAS gets a user variable of its own.
    if (((1 << dst->kind) & 6) && dst->sym->field_8 == 3) {
        tagSYM *old = dst->sym;
        unsigned char align = OperandAlign(t->src);
        tagSYMBOL *name;
        if (align != 0xff && align > 4)
            name = newname_mustalign(6, dst->type.bits & 0xfff, 6, (tagMEMPOOL)0xfff, 1, 0xfff, align);
        else
            name = newname(6, dst->type.bits & 0xfff, 6, (tagMEMPOOL)1, 0, 1);
        tagSYM *u = SymMakeUserVar(name);
        u->field_9 |= 2;
        ItfAddPasForTmpVar(u);
        dst->sym = u;
        if (dst->kind == 1)
            Tuple::ChangeToSym(dst);
        Tuple *use;
        Tuple::FindUseSym(t, old, &use);
        use->sym = u;
        if (use->kind == 1)
            Tuple::ChangeToSym(use);
    }

    Tuple *src = t->src;
    if (((1 << src->kind) & 6) && src->sym->field_8 == 3) {
        tagSYM *old = src->sym;
        if (!old->field_18)
            SymPromoteTmpvar(old, 1);
        if (old->field_8 == 3) {
            Tuple *def = old->field_18;
            unsigned char align = OperandAlign(def->src);
            tagSYMBOL *name;
            if (align != 0xff && align > 4)
                name = newname_mustalign(6, src->type.bits & 0xfff, 6, (tagMEMPOOL)0xfff, 1, 0xfff, align);
            else
                name = newname(6, src->type.bits & 0xfff, 6, (tagMEMPOOL)1, 0, 1);
            tagSYM *u = SymMakeUserVar(name);
            u->field_9 |= 2;
            ItfAddPasForTmpVar(u);
            src->sym = u;
            if (src->kind == 1)
                Tuple::ChangeToSym(src);
            Tuple *d = Tuple::FindDstSym(old->field_18, old);
            d->sym = u;
            if (d->kind == 1)
                Tuple::ChangeToSym(d);
        }
    }

    Tuple *c = MakeIntConst(g_103fa7bc, (int)(t->type.bits & 0xfff));
    ThreadState *th = &tls_thread;
    if (th->field_dcf4 == 0 || FWvmSafe.value) {
        Tuple *mdst = LoMapAddr(dst);
        Tuple *msrc = LoMapAddr(src);
        Tuple *r = Tuple::MakeMultiSrc(0x20c, g_103fa7a8, mdst, msrc, c, t, 0, 0, 0);
        Tuple::Remove(t, 0);
        return r;
    }

    // The slow path: both operands are address-taken, so the assignment becomes an intrinsic
    // that the PAS indices of the two operands are attached to.
    int pas1;
    if ((1 << dst->kind) & 6) {
        pas1 = (int)SSGetPASIndex(dst->sym->field_c->field_4);
        SymSetAddrTaken(dst->sym);
        if (pas1 == 0)
            pas1 = 1;
    } else {
        pas1 = dst->field_28;
    }
    int pas2;
    if ((1 << src->kind) & 6) {
        pas2 = (int)SSGetPASIndex(src->sym->field_c->field_4);
        SymSetAddrTaken(src->sym);
        if (pas2 == 0)
            pas2 = 1;
    } else {
        pas2 = src->field_28;
    }

    unsigned align1 = LoGetCorrectOprAlignment(dst, 16, 16);
    unsigned align2 = LoGetCorrectOprAlignment(src, 16, 16);
    Tuple *mdst = LoMapAddr(dst);
    Tuple *msrc = LoMapAddr(src);

    TupleType threadType = th->field_dca0;
    Tuple *tmp1 = LoMakeTmpVarReg(threadType);
    Tuple *tmp2 = LoMakeTmpVarReg(threadType);
    Tuple *u1 = Tuple::MakeUnary(0x13e, threadType, tmp1, mdst, Tuple::InsertBefore, t);
    Tuple *u2 = Tuple::MakeUnary(0x13e, threadType, tmp2, msrc, Tuple::InsertBefore, t);
    Tuple *m1 = Tuple::MakeTmpUnary(0x50d, threadType, tmp1, Tuple::InsertBefore, t);
    Tuple *m2 = Tuple::MakeTmpUnary(0x50d, threadType, tmp2, Tuple::InsertBefore, t);
    m1->src->sym->field_18 = u1;
    m2->src->sym->field_18 = u2;

    Tuple *v3 = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, c, Tuple::InsertBefore, t);
    Tuple *a1 = MakeIntConst(g_103fa7bc, align1);
    Tuple *v4 = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, a1, Tuple::InsertBefore, t);
    Tuple *a2 = MakeIntConst(g_103fa7bc, align2);
    Tuple *v5 = Tuple::MakeTmpUnary(0x50d, g_103fa7bc, a2, Tuple::InsertBefore, t);

    Tuple *intr = Tuple::MakeIntrinsic(0x553, g_103fa7bc, 0, m1->dst, m2->dst, v3->dst, v4->dst,
                                       0xac, Tuple::InsertBefore, t);
    Tuple::AppendSrc(intr, v5->dst);
    Tuple *set1 = Tuple::MakeSymSet(pas1);
    Tuple::AppendDst(intr, set1);
    Tuple *set2 = Tuple::MakeSymSet(pas2);
    Tuple::AppendSrc(intr, set2);
    Tuple *res = CgiLowerIntrin(intr);
    Tuple::Remove(t, 0);
    return res;
}

