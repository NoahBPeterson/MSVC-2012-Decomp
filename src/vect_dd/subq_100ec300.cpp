// build: ltcg /GS
// Banerjee test for two trapezoidal subscript expressions.
#include <limits.h>
#include <string.h>
#pragma intrinsic(memset)

// The compiler's thread-local state from the offset where this file's link puts it (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char field_0[0xf5d6 - 0xd0];
    bool overflow;                                  // 0xf5d6: a checked operation overflowed
};
extern __declspec(thread) ThreadState tls_d0;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &rhs) : bits(rhs.bits) {}
};
struct VectInfo {
    char field_0[0x34];
    int level;
};
class Tuple {
public:
    char field_0[8];
    unsigned opcode;
    char field_c[4];
    TupleType type;
    int field_14;
    Tuple *prev;
    char field_1c[0xc];
    __int64 value;
    char field_30[0xc];
    VectInfo *loopInfo;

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

class DDSafeIntException {
public:
    static void Overflow() { tls_d0.overflow = true; }
};

namespace msl { namespace utilities {
enum SafeIntError { Success, Overflow };

namespace details {
template<class T, class U, class Policy, int Method> class SafeCastHelper {
public:
    static SafeIntError Cast(U, T &);
};
template<class T, class U, class Policy, int Method> class AdditionHelper {
public:
    static SafeIntError Addition(const T &, const U &, T &);
};
// The matched body of src/vect_dd/checked.cpp. The link sees that it keeps no address: constantA then has a register while
// the second loop runs.
template<> __declspec(noinline) SafeIntError AdditionHelper<int, __int64, DDSafeIntException, 11>::Addition(
    const int &a, const __int64 &b, int &out)
{
    __int64 result;
    if (AdditionHelper<__int64, __int64, DDSafeIntException, 10>::Addition(a, b, result) != Success ||
        result > INT_MAX || result < INT_MIN) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)result;
    return Success;
}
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
    __forceinline void Add(__int64 n)
    {
        details::AdditionHelper<T, __int64, Policy, 11>::Addition(value, n, value);
    }
};
typedef SafeInt<int, DDSafeIntException> Coeff;
template<class U, class T, class P> bool operator<=(U, SafeInt<T, P>);

template<class T, class Policy> SafeInt<T, Policy>::SafeInt() : value(0) {}
}}

typedef msl::utilities::Coeff Coeff;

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

// The matched body of src/vect_dd/loops.cpp: the link sees that the call leaves ecx and edx alone.
__declspec(noinline) int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return loop->loopInfo->level;
}

// The factor of a term: a constant, or 1 for a bare variable.
static __forceinline void InitCoefficient(Coeff *slots, int level, Coefficient *term)
{
    if (!term->factor && term->iv)
        slots[level] = Coeff(1);
    else if (!term->factor)
        slots[level] = Coeff(0);
    else
        slots[level] = Tuple::FixIval(term->factor->value, term->factor->type);
    if (term->negative == 0xff)
        slots[level] = slots[level] * -1;
}

static __forceinline void AddConstant(Coeff &sum, Coefficient *term)
{
    if (term->constant)
        sum.Add(Tuple::FixIval(term->constant->value, term->constant->type));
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

// LessThan, GreaterThan and Equal do not read their last two arguments (their matched bodies only hand them to
// DD_ExtractLoopBoundCoeff, which ignores them); the conv lines tell this file's link so.
// @ 0x100ec300 forced 0,1,2,4,5,6,10,12,14,15,16,17,19,36,20,21,23,24,25,29,31,33,34,35,37,38,39,40,41,42,44,47,48,49,50,52,46,9,43,45,28,32,13,51,3,18,11,22/7,8,26,27,30; conv ?DD_ComputePositionLessThan@DataDependence@@CIXHPAV?$SafeInt@HVDDSafeIntException@@@utilities@msl@@0QAV234@111HQAPAVTuple@@PAUtagDDReference@@3@Z dead=9,10; conv ?DD_ComputePositionGreaterThan@DataDependence@@CIXHPAV?$SafeInt@HVDDSafeIntException@@@utilities@msl@@0QAV234@111HQAPAVTuple@@PAUtagDDReference@@3@Z dead=9,10; conv ?DD_ComputePositionEqual@DataDependence@@CIXHIPAV?$SafeInt@HVDDSafeIntException@@@utilities@msl@@0QAV234@111HQAPAVTuple@@PAUtagDDReference@@3@Z dead=10,11
bool DataDependence::DD_Trapezoidal_Banerjee(unsigned directions, tagDDReference *source, Subscript *a,
                                             tagDDReference *sink, Subscript *b, int common, Tuple **const loops)
{
    Coeff low = 0, high = 0;
    tls_d0.overflow = false;
    Coeff constantA = 0, constantB = 0;
    Coeff highSource[8], highSink[8], lowSource[8], lowSink[8];
    memset(lowSink, 0, sizeof(lowSink));
    memset(lowSource, 0, sizeof(lowSource));
    memset(highSink, 0, sizeof(highSink));
    memset(highSource, 0, sizeof(highSource));

    // Both lists are read before the first loop.
    Coefficient *sinkTerms = b->coefficients;
    Coefficient *term = a->coefficients;
    int countA = 0;
    for (; term; term = term->next) {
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
    for (term = sinkTerms; term; term = term->next) {
        int level = term->iv ? DD_DeriveDoLoopLevelFromIv(term->iv) : 0;
        InitCoefficient(highSink, level, term);
        lowSink[level] = highSink[level];
        AddConstant(constantB, term);
        if (term->variable || term->expression)
            return true;
        ++countB;
    }
    int distance = (constantB - constantA).Value();
    if (tls_d0.overflow)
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
    bool dependent = low <= distance && distance <= high;
    return dependent;
}
