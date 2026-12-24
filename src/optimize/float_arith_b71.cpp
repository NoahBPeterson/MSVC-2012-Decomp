// optimize.obj: folds floating-point arithmetic whose operands are constants.
// build: ltcg /GS
#include "real_constant.h"

class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size, 12..16 the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    char field_0[8];
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[0x24 - 0xd];
    s_realt real;                   // 0x24  of a constant

    static Tuple *MakeFloatConst(TupleType type, s_realt *r);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
};

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

enum FPMOperation { FPM_3 = 3, FPM_E = 0xe, FPM_21 = 0x21 };
unsigned char FPMOperationIsAllowed(FPMOperation op);

Tuple *const_cvt(Tuple *c, TupleType type, Tuple *t);
void __cdecl warning(unsigned int code, int level, ...);

// The compiler's thread state from the offset at which this file's own link puts it.
struct ThreadState {
    char field_50[0xf6f4 - 0x50];
    int field_f6f4;
    char field_f6f8[4];
    unsigned char field_f6fc;           // the warning has been given
};
extern __declspec(thread) ThreadState tls_50;
extern s_realt Flzero;

// fmath.obj's negation (0x100f3460) and comparison (0x1014e140), here so that the link passes their arguments in
// registers. The four operations are called through the table below and keep theirs on the stack.
extern "C" {
int __cdecl _FMput(s_realt *out, double value, short precision, int round);
__declspec(noinline) int __cdecl _FMneg(const s_realt *src, s_realt *out, int round)
{
    volatile double value = src->value;
    return _FMput(out, -value, src->precision, round);
}
__declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}
}

// Another caller, as the other objects have: without one the link folds the mask and Flzero into _FMcompare.
int CompareReals(const s_realt *a, const s_realt *b)
{
    return _FMcompare(4, a, b) ? -1 : _FMcompare(2, a, b);
}

extern "C" {
int __cdecl _FMadd(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMsub(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMmul(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMdiv(const s_realt *a, const s_realt *b, s_realt *out, int round);
}

struct FloatHandler {
    int opcode;
    int (__cdecl *fold)(const s_realt *a, const s_realt *b, s_realt *out, int round);
};
extern const FloatHandler g_100018b8[] = {
    { 0x52c, _FMadd }, { 0x52d, _FMsub }, { 0x52e, _FMmul }, { 0x534, _FMdiv }, { 0, 0 },
};

// Folds dst, an operator whose operand src (and second operand x) is a real constant: negates it, or combines the two
// through the function for the opcode, then converts the result.
// @ 0x10061bc0 open 91% other: every byte agrees with `layout 0,1,25,26,2,3,5,9,23,24,7,4,10,11,12,13,14,15,16,17,18,22,6,8/19,20,21`, but the check cannot name one address in a linked build: the byte table of the switch is addressed 0x50d (the lowest case) before its start, which lies in front of the function (`nobody knows where g_..._here is`)
Tuple *OptApplyFloatArith(Tuple *dst, TupleType type, Tuple *src, Tuple *x)
{
    s_realt real;
    if ((type.bits & 0x1f000) != 0x5000 && dst->opcode != 0x514)
        return 0;
    if (KindOf(src) != 8)
        return 0;
    if (x != 0 && KindOf(x) != 8)
        return 0;
    Tuple *result;
    switch (dst->opcode) {
    case 0x514:
        return const_cvt(src, type, dst);
    case 0x517:
        result = src;
        break;
    case 0x516:
        _FMneg(&src->real, &real, FPMOperationIsAllowed(FPM_21));
        result = Tuple::MakeFloatConst(type, &real);
        Tuple::ReplaceSrc(dst, src, result);
        break;
    case 0x534:
        if (_FMcompare(1, &x->real, &Flzero))
            return 0;
        // fall through: a division is checked like a sum once its divisor is known not to be zero
    case 0x52c:
    case 0x52d:
    case 0x52e: {
        if (!FPMOperationIsAllowed(FPM_E))
            return 0;
        if (!FPMOperationIsAllowed(FPM_3)) {
            if (_FMcompare(1, &src->real, &Flzero))
                return 0;
            if (_FMcompare(1, &x->real, &Flzero))
                return 0;
        }
        const FloatHandler *entry;
        for (entry = g_100018b8; entry->opcode; entry++) {
            if (entry->opcode == dst->opcode)
                break;
        }
        if (entry->fold(&src->real, &x->real, &real, FPMOperationIsAllowed(FPM_21))) {
            if (tls_50.field_f6f4 == 2 && tls_50.field_f6fc == 0) {
                warning(2, 0x2f4);
                tls_50.field_f6fc = 1;
            }
            return 0;
        }
        result = Tuple::MakeFloatConst(type, &real);
        Tuple::ReplaceSrc(dst, src, result);
        break;
    }
    case 0x50d: case 0x510: case 0x512: case 0x51c: case 0x51d: case 0x528: case 0x53d: case 0x553:
        return 0;
    default:
        __assume(0);
    }
    return const_cvt(result, type, dst);
}
