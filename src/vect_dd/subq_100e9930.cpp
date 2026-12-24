// build: ltcg /Ob1
// Checked dependence arithmetic: the bounds of a subscript equation for the direction "*": independent loop
// indices. Each side uses the bounds of its own reference.
class Tuple;
struct tagDDReference;

// The compiler's thread-local state from the offset where this file's link puts it.
struct ThreadState {
    char field_10[0xf5d6 - 0x10];
    bool overflow;                                  // 0xf5d6: a checked operation overflowed
};
extern __declspec(thread) ThreadState tls_10;

class DDSafeIntException {
public:
    static void Overflow() { tls_10.overflow = true; }
};

namespace msl { namespace utilities {
enum SafeIntError { Success, Overflow };

namespace details {
template<class T, class Policy, int Method> class NegationHelper {
public:
    static SafeIntError Negative(T, T &);
};
template<class T, class U, class Policy, int Method> class SafeCastHelper {
public:
    static SafeIntError Cast(U, T &);
};
template<class T, class U, class Policy, int Method> class MultiplicationHelper {
public:
    static SafeIntError Multiply(const T &, const U &, T &);
};
template<class T, class U, class Policy, int Method> class AdditionHelper {
public:
    static SafeIntError Addition(const T &, const U &, T &);
};
template<> SafeIntError NegationHelper<int, DDSafeIntException, 1>::Negative(int value, int &out)
{
    if (value == (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = -value;
    return Success;
}
template<> SafeIntError SafeCastHelper<int, __int64, DDSafeIntException, 4>::Cast(__int64 value, int &out)
{
    if (value > 0x7fffffff || value < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)value;
    return Success;
}
template<> SafeIntError MultiplicationHelper<int, int, DDSafeIntException, 1>::Multiply(
    const int &a, const int &b, int &out)
{
    __int64 product = (__int64)a * b;
    if (product > 0x7fffffff || product < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)product;
    return Success;
}
template<> SafeIntError AdditionHelper<int, int, DDSafeIntException, 6>::Addition(
    const int &a, const int &b, int &out)
{
    __int64 sum = (__int64)a + b;
    if (sum > 0x7fffffff || sum < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)sum;
    return Success;
}
}

template<class T, class Policy> class SafeInt {
    T value;
public:
    __forceinline SafeInt(T n) : value(n) {}
    T Value() const { return value; }
    SafeInt operator-() const;
    SafeInt operator+(SafeInt) const;
    SafeInt operator-(SafeInt) const;
    SafeInt operator*(SafeInt) const;
    template<class U> SafeInt &operator=(const U &);
    template<class U> SafeInt operator+(U) const;
    template<class U> SafeInt operator-(U) const;
    template<class U> SafeInt operator*(U) const;
    template<class U> bool operator<=(U) const;
    template<class U> bool operator>=(U) const;
};

typedef SafeInt<int, DDSafeIntException> Coeff;
typedef details::SafeCastHelper<int, __int64, DDSafeIntException, 4> Narrow;
typedef details::AdditionHelper<int, int, DDSafeIntException, 6> Add;
typedef details::MultiplicationHelper<int, int, DDSafeIntException, 1> Mul;

template<> __declspec(noinline) Coeff Coeff::operator-() const
{
    int result;
    details::NegationHelper<int, DDSafeIntException, 1>::Negative(value, result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator+(Coeff rhs) const
{
    int result = 0;
    Add::Addition(value, rhs.Value(), result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator-(Coeff rhs) const
{
    int result = 0;
    Narrow::Cast((__int64)value - rhs.Value(), result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator*(Coeff rhs) const
{
    int result = 0;
    Mul::Multiply(value, rhs.Value(), result);
    return result;
}
template<class T, class P> template<class U> __declspec(noinline)
bool SafeInt<T, P>::operator>=(U) const
{
    return value >= 0;
}
template bool Coeff::operator>=<int>(int) const;
}}

typedef msl::utilities::Coeff Coeff;

// Split signed coefficients before the checked arithmetic on each endpoint. Macros, as the original computes the operand
// once for the test and again for the value.
#define POSITIVE_PART(x) ((x) >= 0 ? (x) : Coeff(0))
#define NEGATIVE_PART(x) ((x) >= 0 ? Coeff(0) : -(x))
// The same with the test done already: the whole-program build shares two tests of one coefficient when no call lies
// between them. The compiler evaluates these operands from the right, so the later term makes the test.
#define POSITIVE_IF(c, x) ((c) ? (x) : Coeff(0))
#define NEGATIVE_IF(c, x) ((c) ? Coeff(0) : -(x))

class DataDependence {
    static int DD_ExtractLoopBoundCoeff_ForRef(int, int, bool, int, Tuple *[], tagDDReference *);
    static void DD_ComputePositionAny(int, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                      Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
};

// @ 0x100e9930 forced 0,1,3,4,6,7,9,10,12,14,15,17,18,20,21,23,24,26,28,29,30,31,33,34,36,38,39,41,42,44,46,47,49,50,52,54,55,57,58,60,62,63,13,27,8,11,22,25,5,16,61/2,19,32,35,37,40,43,45,48,51,53,56,59; csplit @81; csplit @82; order 38 25 < 24 < 26 < 27
void DataDependence::DD_ComputePositionAny(
    int level, Coeff *low, Coeff *high,
    Coeff *const lowSource, Coeff *const lowSink, Coeff *const highSource, Coeff *const highSink,
    int common, Tuple **const loops, tagDDReference *source, tagDDReference *sink)
{
    Coeff lowerA = DD_ExtractLoopBoundCoeff_ForRef(level, 0, false, common, loops, source);
    Coeff upperA = DD_ExtractLoopBoundCoeff_ForRef(level, 0, true, common, loops, source);
    Coeff lowerB = DD_ExtractLoopBoundCoeff_ForRef(level, 0, false, common, loops, sink);
    Coeff upperB = DD_ExtractLoopBoundCoeff_ForRef(level, 0, true, common, loops, sink);

    tls_10.overflow = false;
    bool positive;
    *low = *low - NEGATIVE_IF(positive, lowSource[level]) * upperA
        + POSITIVE_IF(positive = lowSource[level] >= 0, lowSource[level]) * lowerA
        - POSITIVE_PART(lowSink[level]) * upperB + NEGATIVE_PART(lowSink[level]) * lowerB;
    if (tls_10.overflow)
        *low = Coeff((int)0x80000000);
    tls_10.overflow = false;
    *high = *high + POSITIVE_PART(highSource[level]) * upperA - NEGATIVE_PART(highSource[level]) * lowerA
        + NEGATIVE_IF(positive, highSink[level]) * upperB
        - POSITIVE_IF(positive = highSink[level] >= 0, highSink[level]) * lowerB;
    if (tls_10.overflow)
        *high = Coeff(0x7fffffff);

    for (int i = 1; i <= level - 1; ++i) {
        Coeff loA = DD_ExtractLoopBoundCoeff_ForRef(level, i, false, common, loops, source);
        Coeff hiA = DD_ExtractLoopBoundCoeff_ForRef(level, i, true, common, loops, source);
        Coeff loB = DD_ExtractLoopBoundCoeff_ForRef(level, i, false, common, loops, sink);
        Coeff hiB = DD_ExtractLoopBoundCoeff_ForRef(level, i, true, common, loops, sink);

        tls_10.overflow = false;
        lowSource[i] = lowSource[i] - NEGATIVE_IF(positive, lowSource[level]) * hiA
            + POSITIVE_IF(positive = lowSource[level] >= 0, lowSource[level]) * loA;
        if (tls_10.overflow)
            lowSource[i] = Coeff(0x7fffffff);
        tls_10.overflow = false;
        lowSink[i] = lowSink[i] + POSITIVE_PART(lowSink[level]) * hiB - NEGATIVE_PART(lowSink[level]) * loB;
        if (tls_10.overflow)
            lowSink[i] = Coeff(0x7fffffff);
        tls_10.overflow = false;
        highSource[i] = highSource[i] + POSITIVE_PART(highSource[level]) * hiA - NEGATIVE_PART(highSource[level]) * loA;
        if (tls_10.overflow)
            highSource[i] = Coeff(0x7fffffff);
        tls_10.overflow = false;
        highSink[i] = highSink[i] - NEGATIVE_IF(positive, highSink[level]) * hiB
            + POSITIVE_IF(positive = highSink[level] >= 0, highSink[level]) * loB;
        if (tls_10.overflow)
            highSink[i] = Coeff(0x7fffffff);
    }
}
