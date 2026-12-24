// Lowering: whether an assignment of 16 bytes of memory can be a move through an xmm register (lower.obj).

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

// An option of the compiler, declared as its public name says.
template <class T, class Validate> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
void __fastcall SsrChangeAlignment(tagSYMBOL *sym, unsigned char align);

// The compiler's per-thread state. What the flags stand for is not known.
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
