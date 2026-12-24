// build: ltcg /Ob1
// @ 0x100e9200 open 93% frame: checked chain temporaries, sign-test sharing and cold block placement differ
// Strict dependence distance. One iteration is reserved between source and sink.
class Tuple;
struct tagDDReference;

extern "C" unsigned long __readfsdword(unsigned long offset);
extern "C" unsigned long _tls_index;

struct DDTlsBlock {
    char field_0[0xf5d6];
    bool overflow; // 0xf5d6, set by a checked operation that overflowed
};
static __forceinline DDTlsBlock *DDTls() { return (DDTlsBlock *)((void **)__readfsdword(0x2c))[_tls_index]; }

class DDSafeIntException {
public:
    static void Overflow() { DDTls()->overflow = true; }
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
    SafeInt() : value(0) {}
    SafeInt(T n) : value(n) {}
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
    int result = 0;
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
SafeInt<T, P> SafeInt<T, P>::operator-(U rhs) const
{
    T result = 0;
    details::SafeCastHelper<T, __int64, P, 4>::Cast((__int64)value - rhs, result);
    return result;
}
template Coeff Coeff::operator-<int>(int) const;

template<class T, class P> template<class U>
bool SafeInt<T, P>::operator>=(U rhs) const
{
    return value >= rhs;
}
template bool Coeff::operator>=<int>(int) const;
}}

class DataDependence {
    static int DD_ExtractLoopBound(Tuple *, bool, int, int);
    static int DD_ExtractLoopBoundCoeff(int, int, bool, int, Tuple *[], tagDDReference *, tagDDReference *);
    static void __fastcall DD_ComputePositionLessThan(
        int,
        msl::utilities::SafeInt<int, DDSafeIntException> *,
        msl::utilities::SafeInt<int, DDSafeIntException> *,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        int,
        Tuple ** const,
        tagDDReference *,
        tagDDReference *);
};

__declspec(noinline) int DataDependence::DD_ExtractLoopBoundCoeff(int level, int index, bool upper, int common,
                                                                  Tuple *loops[], tagDDReference *, tagDDReference *)
{
    if (level > common)
        return upper ? 0x7fffffff : (int)0x80000000;
    return DD_ExtractLoopBound(loops[level], upper, level, index);
}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

// Sign tests and contributions evaluate the checked expressions separately.
#define POSITIVE_PART(x) ((x) >= 0 ? (x) : Coeff(0))
#define NEGATIVE_PART(x) ((x) >= 0 ? Coeff(0) : -(x))

void DataDependence::DD_ComputePositionLessThan(
    int level, Coeff *low, Coeff *high,
    Coeff *const lowSource, Coeff *const lowSink, Coeff *const highSource, Coeff *const highSink,
    int common, Tuple **const loops, tagDDReference *source, tagDDReference *sink)
{
    Coeff upper = DD_ExtractLoopBoundCoeff(level, 0, true, common, loops, source, sink);
    Coeff lower = DD_ExtractLoopBoundCoeff(level, 0, false, common, loops, source, sink);
    DDTls()->overflow = false;
    *low = *low - POSITIVE_PART(NEGATIVE_PART(lowSource[level]) + lowSink[level]) * (upper - 1)
        + (NEGATIVE_PART(NEGATIVE_PART(lowSource[level]) + lowSink[level]) + POSITIVE_PART(lowSource[level])) * lower
        - lowSink[level];
    if (DDTls()->overflow)
        *low = Coeff((int)0x80000000);
    DDTls()->overflow = false;
    *high = *high + POSITIVE_PART(POSITIVE_PART(highSource[level]) - highSink[level]) * (upper - 1)
        - (NEGATIVE_PART(POSITIVE_PART(highSource[level]) - highSink[level]) + NEGATIVE_PART(highSource[level])) * lower
        - highSink[level];
    if (DDTls()->overflow)
        *high = Coeff(0x7fffffff);

    // Carry the bound coefficients back into each outer dimension.
    for (int i = 1; i <= level - 1; ++i) {
        Coeff lo = DD_ExtractLoopBoundCoeff(level, i, false, common, loops, source, sink);
        Coeff hi = DD_ExtractLoopBoundCoeff(level, i, true, common, loops, source, sink);
        DDTls()->overflow = false;
        lowSource[i] = lowSource[i] + POSITIVE_PART(lowSource[level]) * lo;
        if (DDTls()->overflow)
            lowSource[i] = Coeff(0x7fffffff);
        DDTls()->overflow = false;
        lowSink[i] = lowSink[i] + POSITIVE_PART(NEGATIVE_PART(lowSource[level]) + lowSink[level]) * hi
            - NEGATIVE_PART(NEGATIVE_PART(lowSource[level]) + lowSink[level]) * lo;
        if (DDTls()->overflow)
            lowSink[i] = Coeff(0x7fffffff);
        DDTls()->overflow = false;
        highSource[i] = highSource[i] - NEGATIVE_PART(highSource[level]) * lo;
        if (DDTls()->overflow)
            highSource[i] = Coeff(0x7fffffff);
        DDTls()->overflow = false;
        highSink[i] = highSink[i] - POSITIVE_PART(POSITIVE_PART(highSource[level]) - highSink[level]) * hi
            + NEGATIVE_PART(POSITIVE_PART(highSource[level]) - highSink[level]) * lo;
        if (DDTls()->overflow)
            highSink[i] = Coeff(0x7fffffff);
    }
}
