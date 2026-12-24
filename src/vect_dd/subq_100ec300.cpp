// build: /GS
// Banerjee test for two trapezoidal subscript expressions.
#include <string.h>
#include "accessors.h"
CHECKED_READ(factor)
CHECKED_READ(constant)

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
struct DependenceState { char field_0[0xf5d6]; bool overflow; };
extern __declspec(thread) DependenceState tls_0;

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
    SafeInt() : value(0) {}
    SafeInt(T n) : value(n) {}
    T Value() const { return value; }
    SafeInt operator-(SafeInt) const;
    template<class U> SafeInt &operator=(const U &);
    template<class U> SafeInt operator*(U) const;
    template<class U> bool operator<=(U) const;
    void Add(__int64 n) {
        details::AdditionHelper<T, __int64, Policy, 11>::Addition(value, n, value);
    }
};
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

static __forceinline void initCoefficient(Coeff &slot, Coefficient *term)
{
    if (Read_factor(term))
        slot = Tuple::FixIval(Read_factor(term)->value, term->factor->type);
    else
        slot = Coeff(term->iv ? 1 : 0);
    if (term->negative == 0xff)
        slot = slot * -1;
}

// @ 0x100ec300 open 84% frame: the two coefficient scans use different slots and the position calls keep unused arguments
bool DataDependence::DD_Trapezoidal_Banerjee(unsigned directions, tagDDReference *source, Subscript *a,
                                             tagDDReference *sink, Subscript *b, int common, Tuple **const loops)
{
    tls_0.overflow = false;
    Coeff low, high, constantA, constantB;
    Coeff highSource[8], highSink[8], lowSource[8], lowSink[8];
    memset(lowSink, 0, sizeof(lowSink));
    memset(lowSource, 0, sizeof(lowSource));
    memset(highSink, 0, sizeof(highSink));
    memset(highSource, 0, sizeof(highSource));

    int countA = 0;
    for (Coefficient *term = a->coefficients; term; term = term->next) {
        int level = term->iv ? DD_DeriveDoLoopLevelFromIv(term->iv) : 0;
        initCoefficient(highSource[level], term);
        lowSource[level] = highSource[level];
        if (Read_constant(term))
            constantA.Add(Tuple::FixIval(Read_constant(term)->value, term->constant->type));
        if (term->variable || term->expression)
            return true;
        ++countA;
    }
    // Slot zero holds the term count. The remaining slots are indexed by loop level.
    lowSource[0] = highSource[0] = Coeff(countA);

    int countB = 0;
    for (Coefficient *term = b->coefficients; term; term = term->next) {
        int level = term->iv ? DD_DeriveDoLoopLevelFromIv(term->iv) : 0;
        initCoefficient(highSink[level], term);
        lowSink[level] = highSink[level];
        if (Read_constant(term))
            constantB.Add(Tuple::FixIval(Read_constant(term)->value, term->constant->type));
        if (term->variable || term->expression)
            return true;
        ++countB;
    }
    int distance = (constantB - constantA).Value();
    if (tls_0.overflow)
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
        case 3:
            DD_ComputePositionEqual(level, directions, &low, &high, lowSource, lowSink, highSource, highSink, common, loops, source, sink);
            break;
        }
    }
    return low <= distance && distance <= high;
}
