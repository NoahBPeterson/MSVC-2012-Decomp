// lower.obj: a signed division, remainder or both (0x534, 0x535, 0x536) by a power of two, made from shifts and masks.
// build: ltcg

struct tagSYM;
struct tagSYMBOL;

// As in tuple.h, with the small members always inline: the original has no call to them.
class TupleType {
public:
    unsigned bits;
    __forceinline explicit TupleType(unsigned value) : bits(value) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                    // 0x24
    union {
        tagSYM *reg;                // 0x28
        char value[8];              //       of a constant, an __int64
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *left, Tuple *right,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *flags, Tuple *setter,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                // 0x18: of a flags register, the tuple that sets it
};


class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The thread's block.
struct ThreadBlock {
    char field_0[0xdcf4];
    int field_dcf4;                 // 0xdcf4
    char field_dcf8[0x36fc];
    char *registers;                // 0x113f4: the table of the machine's registers, 0x64 bytes each
};
__declspec(thread) ThreadBlock tls_0;       // defined here so that the file's own link gives it offset 0

extern TupleType g_103fa6fc;        // of the flags
extern TupleType g_103fa7d0;        // two bytes
extern TupleType g_103fa7a8;        // one byte

__int64 log2_64(__int64 value);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYMBOL *newlabel();

// Its body is here so that the compiler sees which registers it leaves alone, as in the whole-program link.
__declspec(noinline) __int64 our_abs64(__int64 value)
{
    if (value >= 0)
        return value;
    return -value;
}

static __forceinline unsigned short SizeOf(TupleType type)
{
    return type.bits & 0xfff;
}

// Read as 16 bits, which gives the 16-bit `and` of the original.
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return *(unsigned short *)&t->type & 0xfff;
}

static __forceinline tagSYM *RegisterAt(unsigned offset)
{
    return (tagSYM *)(tls_0.registers + offset);
}

// @ 0x1014d5f0 open 92% regalloc: with frame align pad, speed off, counts entry=1000 fill, reg _divisor$1#1 eax (this alone gives the divisor's halves the original's stack slots), reg s1732 eax, reg t1368 edx and reg t1410 edx about six places are left, block order aside: the high half of divisor stays in memory in `divisor -= 1` (the original loads it into ebx, adc ebx, -1, and stores it), its low half is inverted in memory for ~divisor (ecx in the original), a zero is pushed as a constant, and two loads of t->dst are merged into a shared tail (headmerge off for the two MakeUnary calls undoes a part). ebx is refused for the high half: its cover scores nothing. `divisor - 1` written out in both places puts it into ebx, but then 1 is subtracted from a register instead of -1 added
Tuple *LoDivOrRemByPow2(Tuple *t)
{
    int safe = tls_0.field_dcf4 && !FWvmSafe;
    Tuple *src = t->src;
    TupleType type = t->type;
    int isSigned = type.BaseType() == 1;
    __int64 value = *(__int64 *)src->next->value;
    __int64 divisor = our_abs64(value);

    if (divisor == 2) {
        if (t->opcode == 0x536)
            return 0;
    } else if (divisor == 1) {
        if (t->opcode == 0x536) {
            Tuple::MakeUnary(0x13b, type, t->dst, src, Tuple::InsertBefore, t);
            return Tuple::MakeUnary(0x13b, type, t->dst->next, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, t);
        }
        if (t->opcode == 0x535)
            return Tuple::MakeUnary(0x13b, type, t->dst, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, t);
        if (t->opcode == 0x534)
            return Tuple::MakeUnary(0x13b, type, t->dst, src, Tuple::InsertBefore, t);
    }
    if (!isSigned)
        return 0;

    if (safe && t->opcode == 0x535 && SizeOf(t) <= 4) {
        // The remainder without a sign word: keep the low bits and the sign, and extend a negative result.
        Tuple *result = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, result, src, Tuple::InsertBefore, t);
        divisor -= 1;
        Tuple *test = Tuple::MakeBinary(0xa, type, result, result,
                                        Tuple::MakeIntConst(type, (1i64 << ((type.bits & 0xfff) * 8 - 1)) | divisor),
                                        Tuple::InsertBefore, t);
        Tuple *done = Tuple::MakeLabel(newlabel());
        Tuple *flags = Tuple::MakeTmpReg(g_103fa6fc);
        flags->reg = RegisterAt(0x89e4);
        flags->sym->field_18 = test;
        Tuple::AppendDst(test, flags);
        Tuple::MakeBranch(0xff, 6, done, flags, flags->sym->field_18, Tuple::InsertBefore, t);
        Tuple::MakeBinary(0x29e, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        Tuple::MakeBinary(0x16d, type, result, result, Tuple::MakeIntConst(type, ~divisor), Tuple::InsertBefore, t);
        Tuple::MakeBinary(3, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        Tuple::InsertBefore(t, done);
        return Tuple::MakeUnary(0x13b, type, t->dst, result, Tuple::InsertBefore, t);
    }

    // The value and its sign word.
    Tuple *low;
    Tuple *high;
    if (SizeOf(type) <= 1) {
        Tuple *wide = LoMakeTmpVarReg(g_103fa7d0);
        wide->reg = RegisterAt(0xce4);
        // The original passes the opcode and the type the wrong way round.
        Tuple::MakeUnary(g_103fa7d0.bits, TupleType(0x19), wide, src, Tuple::InsertBefore, t);
        tagSYM *sym = wide->sym;
        low = Tuple::MakeReg(0x4fb, g_103fa7a8, SymMakeEquiv(sym, g_103fa7a8, 1, 0), RegisterAt(0x1324));
        high = Tuple::MakeReg(0x4fb, g_103fa7a8, SymMakeEquiv(sym, g_103fa7a8, 1, 1), RegisterAt(0x1964));
    } else {
        low = LoMakeTmpVarReg(type);
        low->reg = RegGetSubReg(RegisterAt(0x64), (type.bits & 0xfff) * 8, 0);
        Tuple *extend = Tuple::MakeUnary(SizeOf(type) != 2 ? 0x1a : 0x70, type, low, src, Tuple::InsertBefore, t);
        high = LoMakeTmpVarReg(type);
        high->reg = RegGetSubReg(RegisterAt(0x12c), (type.bits & 0xfff) * 8, 0);
        Tuple::AppendDst(extend, high);
    }

    __int64 shift;
    if (divisor == 2) {
        if (t->opcode == 0x535) {
            Tuple::MakeBinary(0xa, type, low, low, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
            Tuple::MakeBinary(0x2b5, type, low, low, high, Tuple::InsertBefore, t);
        } else {
            Tuple::MakeBinary(0x29e, type, low, low, high, Tuple::InsertBefore, t);
            shift = 1;
        }
    } else {
        Tuple::MakeBinary(0xa, type, high, high, Tuple::MakeIntConst(type, divisor - 1), Tuple::InsertBefore, t);
        Tuple::MakeBinary(3, type, low, low, high, Tuple::InsertBefore, t);
        shift = log2_64(divisor);
    }

    Tuple *quotient;
    if (t->opcode == 0x536) {
        quotient = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, quotient, low, Tuple::InsertBefore, t);
    } else {
        quotient = low;
    }
    if (t->opcode != 0x534) {
        if (divisor > 2)
            Tuple::MakeBinary(0xa, type, low, low, Tuple::MakeIntConst(type, divisor - 1), Tuple::InsertBefore, t);
        Tuple::MakeBinary(0x29e, type, low, low, high, Tuple::InsertBefore, t);
    }
    if (t->opcode != 0x535) {
        Tuple::MakeBinary(0x21a, type, quotient, quotient, Tuple::MakeIntConst(type, shift), Tuple::InsertBefore, t);
        if (value < 0)
            Tuple::MakeUnary(0x169, type, quotient, quotient, Tuple::InsertBefore, t);
    }
    if (t->opcode == 0x536) {
        Tuple::MakeUnary(0x13b, type, t->dst->next, low, Tuple::InsertBefore, t);
        low = quotient;
    }
    return Tuple::MakeUnary(0x13b, type, t->dst, low, Tuple::InsertBefore, t);
}
