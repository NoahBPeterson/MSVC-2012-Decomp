// build: ltcg /GS
// const_cvt from reader.obj: a constant operand converted to another type at compile time.
extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}

class TupleType {
public:
    union {
        unsigned bits;                                  // bits 12..16: the base type
        unsigned short size : 12;
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
    // noalias: the original was linked as a whole program, so the compiler knew that EquivType only reads the two types.
    // `from` then does not stay live after the calls, and shares its stack slot.
    __declspec(noalias) static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
// Base types 1 to 4. The two compares repeat what the mask already says, as the original does.
#define IS_INT_TYPE(t) (((1 << (t).BaseType()) & 0x1e) || (t).BaseType() == 3 || (t).BaseType() == 4)

#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8;
    short precision;                // 0x0a
};

class Tuple {
public:
    char field_0[0x10];
    TupleType type;                 // 0x10
    char field_14[0x10];
    union {
        s_realt real;               // 0x24: a floating constant
        struct {
            int field_24;
            __int64 intValue;       // 0x28: an integer constant
        };
    };

    static Tuple *MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *leaf);
    static void Free(Tuple *t);
};
#pragma pack(pop)

struct ThreadState {
    char field_a0[0xdd30 - 0xa0];
    int FromInlining;
};
extern __declspec(thread) ThreadState tls_a0;
enum FPMOperation {};
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
void __cdecl warning(unsigned level, int number, ...);

extern TupleType g_103ea4b8;
extern TupleType g_103ea4d8;        // 8-byte float
extern TupleType g_103ea4dc;        // 4-byte float

// The conversions of fmath.obj (src/fmath). They are __cdecl by their names; the link sees their bodies and passes the
// arguments in registers. The last parameter of _FMrt_trunc is one that it does not read: the original passes `push ecx`.
int __cdecl _FMcheck(double *, short, int);
extern "C" {
__declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
__declspec(noinline) int __cdecl _FMrt_trunc(s_realt *src, int precision, int)
{
    int status = 0;
    if (precision == 8)
        src->precision = 8;
    else if (precision == 4) {
        float value;
        status = _FMrt_r4(src, &value);
        src->value = value;
        src->precision = 4;
    }
    return status;
}
}

// With the floating-point environment in use c2 stores a copied double and reads it back, as the original does with
// `source` below. A volatile double gives the same instructions, but then `real` cannot share its stack slot.
#pragma float_control(precise, on)
#pragma fenv_access(on)
// @ 0x10147fb0 forced 0,3,25,38,39,40,42,43,44,45,41,4,5,6,13,14,15,16,17,20,24,37,7,8,9,12,34,36,35,21,22,23,26,27,28,30,31,33,29,10,11,32/1,2,18,19; frame align pad; reg t328 esi
Tuple *__fastcall const_cvt(Tuple *leaf, TupleType type, Tuple *instr)
{
    TupleType from = leaf->type;
    TupleType ty = type;            // EquivType gets the address of `type`, the rest works on this copy
    s_realt real;                   // also the place of the narrowed float below

    if (ty.bits == g_103ea4b8.bits && ((1 << from.BaseType()) & 0x1e))
        return leaf;

    if (IS_INT_TYPE(ty)) {
        if (!IS_INT_TYPE(from)) {
            if (ty.size == 8)
                return 0;
            double source = leaf->real.value;
            int number;
            if (ty.BaseType() == 1)
                number = (int)source;
            else
                number = (unsigned)source;
            Tuple *old = leaf;
            leaf = Tuple::MakeIntConst(ty, number);
            if (instr)
                Tuple::ReplaceSrc(instr, old, leaf);
            else
                Tuple::Free(old);
        } else {
            __int64 value = leaf->intValue;
            int shift = (8 - (ty.bits & 0xfff)) * 8;
            if (ty.BaseType() == 2 || ty.BaseType() == 4)
                value &= ~(unsigned __int64)0 >> shift;
            else
                value = value << shift >> shift;
            leaf->intValue = value;
            leaf->type = ty;
            return leaf;
        }
    } else if ((1 << from.BaseType()) & 0x1e) {
        if (from.size == 8)
            return 0;
        int number = (int)leaf->intValue;
        if ((from.bits & 0x1f000) == 0x1000)
            real.value = number;
        else
            real.value = (unsigned)number;
        real.precision = 4;
        _FMrt_trunc(&real, ty.bits & 0xfff, 0);
        Tuple *old = leaf;
        leaf = Tuple::MakeFloatConst(ty, &real);
        if (instr)
            Tuple::ReplaceSrc(instr, old, leaf);
        else
            Tuple::Free(old);
    } else if (FPMOperationIsAllowed((FPMOperation)0xf)) {
        if (TupleType::EquivType(type, from))
            return leaf;
        if (!FPMOperationIsAllowed((FPMOperation)2))
            return 0;
        if (TupleType::EquivType(type, g_103ea4dc)) {
            float &value = *(float *)&real.value;
            if (_FMrt_r4(&leaf->real, &value) && !tls_a0.FromInlining)
                warning(2, 0x2f4);
            leaf->real.value = value;
            leaf->real.precision = 4;
        } else {
            if (!TupleType::EquivType(from, g_103ea4dc) || !TupleType::EquivType(type, g_103ea4d8))
                return 0;
            leaf->real.precision = 8;
        }
    }
    leaf->type = type;
    return leaf;
}
