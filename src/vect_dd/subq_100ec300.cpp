// build: ltcg /GS
// Banerjee test for two trapezoidal subscript expressions.
#include <string.h>
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &rhs) : bits(rhs.bits) {}
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x14];
    __int64 value;

    static __int64 FixIval(__int64, TupleType);
};
struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Tuple *constant;
    Tuple *expression;
    Tuple *factor;
    Tuple *variable;
    unsigned char field_18, field_19, negative, field_1b;
};
struct Subscript {
    Subscript *next;
    Coefficient *coefficients;
};
struct tagDDReference;
class DDSafeIntException;
// The part of the thread state from offset 0xe0, where this file's own link puts it (docs/codegen.md, "Thread-local state").
struct DependenceState { char field_e0[0xf5d6 - 0xe0]; bool overflow; };
extern __declspec(thread) DependenceState tls_e0;

namespace msl { namespace utilities {
enum SafeIntError { Success, Overflow };
namespace details {
template<class T, class U, class Policy, int Method> class AdditionHelper {
public:
    static SafeIntError Addition(const T &, const U &, T &);
};
}
template<class T, class Policy> class SafeInt {
    T value;
public:
    SafeInt();
    __forceinline SafeInt(T n) : value(n) {}
    __forceinline T Value() const { return value; }
    SafeInt operator-(SafeInt) const;
    template<class U> SafeInt &operator=(const U &);
    template<class U> SafeInt operator*(U) const;
    template<class U> bool operator<=(U) const;
    __forceinline void Add(__int64 n) {
        details::AdditionHelper<T, __int64, Policy, 11>::Addition(value, n, value);
    }
};
template<class T, class Policy> SafeInt<T, Policy>::SafeInt() : value(0) {}
template<class U, class T, class Policy> bool operator<=(U, SafeInt<T, Policy>);
}}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

class DataDependence {
    static bool DD_Trapezoidal_Banerjee(unsigned, tagDDReference *, Subscript *, tagDDReference *,
                                        Subscript *, int, Tuple **const);
    static void DD_ComputePositionAny(int, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                      Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
    static void DD_ComputePositionLessThan(int, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                           Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
    static void DD_ComputePositionGreaterThan(int, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                              Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
    static void DD_ComputePositionEqual(int, unsigned, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                        Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *);
};

// The factor of a term: a constant, or 1 for a bare variable.
static __forceinline void InitCoefficient(Coeff *slots, int level, Coefficient *term)
{
    if (!term->factor && term->iv) {
        slots[level] = Coeff(1);
        _ReadWriteBarrier();
    } else if (!term->factor)
        slots[level] = Coeff(0);
    else
        slots[level] = Tuple::FixIval(term->factor->value, term->factor->type);
    if (term->negative == 0xff)
        slots[level] = slots[level] * -1;
}

static __forceinline void AddConstant(Coeff &sum, Coefficient *term)
{
    Tuple *constant = term->constant;
    _ReadWriteBarrier();                             // the original reads the member again for its type
    if (constant)
        sum.Add(Tuple::FixIval(constant->value, term->constant->type));
}

// The array constructor ??_H stays a call at this depth; what is __forceinline is still inlined.
#pragma inline_depth(0)
// Another user of the array constructor ??_H. In c2.dll it has many; with this file's one alone, the link would drop the
// arguments that never vary.
struct OtherElement { OtherElement(); char pad[12]; };
void UseOthers(OtherElement *);
void FillOthers()
{
    OtherElement list[7];
    UseOthers(list);
}

// @ 0x100ec300 open 91% schedule: left are the order of the start, two dummy pushes for source and sink (the position functions do not read them, their bodies are not in this file), the array constructor kept in a register, 4 bytes of frame, the slots of lowSource and lowSink exchanged, and the block order; fit found nothing that proves it
bool DataDependence::DD_Trapezoidal_Banerjee(unsigned directions, tagDDReference *source, Subscript *a,
                                             tagDDReference *sink, Subscript *b, int common, Tuple **const loops)
{
    tls_e0.overflow = false;
    Coeff low = 0, high = 0, constantA = 0, constantB = 0;
    Coeff highSource[8], highSink[8], lowSource[8], lowSink[8];
    memset(lowSink, 0, sizeof(lowSink));
    memset(lowSource, 0, sizeof(lowSource));
    memset(highSink, 0, sizeof(highSink));
    memset(highSource, 0, sizeof(highSource));

    int countA = 0;
    for (Coefficient *term = a->coefficients; term; term = term->next) {
        int level = term->iv ? DD_DeriveDoLoopLevelFromIv(term->iv) : 0;
        InitCoefficient(highSource, level, term);
        lowSource[level] = highSource[level];
        AddConstant(constantA, term);
        if (term->variable || term->expression)
            return true;
        ++countA;
    }
    // Slot zero holds the term count. The remaining slots are indexed by loop level.
    lowSource[0] = highSource[0] = Coeff(countA);

    int countB = 0;
    for (Coefficient *term = b->coefficients; term; term = term->next) {
        int level = term->iv ? DD_DeriveDoLoopLevelFromIv(term->iv) : 0;
        InitCoefficient(highSink, level, term);
        lowSink[level] = highSink[level];
        AddConstant(constantB, term);
        if (term->variable || term->expression)
            return true;
        ++countB;
    }
    int distance = (constantB - constantA).Value();
    if (tls_e0.overflow)
        return true;
    lowSink[0] = highSink[0] = Coeff(countB);

    // The packed depth is followed from the inside out, two direction bits per level.
    for (int level = (directions >> 28) & 7; level >= 1; --level) {
        switch ((directions >> (2 * level)) & 3) {
        case 0:
            DD_ComputePositionAny(level, &low, &high, lowSource, lowSink, highSource, highSink, common, loops, source, sink);
            break;
        case 1:
            DD_ComputePositionLessThan(level, &low, &high, lowSource, lowSink, highSource, highSink, common, loops, source, sink);
            break;
        case 2:
            DD_ComputePositionGreaterThan(level, &low, &high, lowSource, lowSink, highSource, highSink, common, loops, source, sink);
            break;
        default:
            DD_ComputePositionEqual(level, directions, &low, &high, lowSource, lowSink, highSource, highSink, common, loops, source, sink);
            break;
        }
    }
    return low <= distance && distance <= high;
}
