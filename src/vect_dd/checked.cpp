// build: /Ob1
// Checked coefficient arithmetic used by vector dependence analysis.
#include <limits.h>

extern __declspec(thread) bool tls_f5d6; // overflow during dependence analysis
class DDSafeIntException {
public:
    static void Overflow() { tls_f5d6 = true; }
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

// @ 0x100e9120 forced 0,2,3/1
template<> SafeIntError NegationHelper<int, DDSafeIntException, 1>::Negative(int value, int &out)
{
    if (value == INT_MIN) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = -value;
    return Success;
}

// @ 0x100eae20 forced 0,1,2,3,5,4
template<> SafeIntError SafeCastHelper<int, __int64, DDSafeIntException, 4>::Cast(__int64 value, int &out)
{
    if (value > INT_MAX || value < INT_MIN) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)value;
    return Success;
}

// @ 0x100ea600 forced 0,1,2,3,5,4
template<> SafeIntError MultiplicationHelper<int, int, DDSafeIntException, 1>::Multiply(
    const int &a, const int &b, int &out)
{
    __int64 product = (__int64)a * b;
    if (product > INT_MAX || product < INT_MIN) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)product;
    return Success;
}

// @ 0x100ea680 forced 0,1,2,3,5,4
template<> SafeIntError AdditionHelper<int, int, DDSafeIntException, 6>::Addition(
    const int &a, const int &b, int &out)
{
    __int64 sum = (__int64)a + b;
    if (sum > INT_MAX || sum < INT_MIN) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)sum;
    return Success;
}

// @ 0x101ae130 forced 0,1,2,3,4,5,6,7,8,18,19/9,17,10,11,12,13,14,15,16
template<> SafeIntError AdditionHelper<__int64, __int64, DDSafeIntException, 10>::Addition(
    const __int64 &a, const __int64 &b, __int64 &out)
{
    __int64 sum = a + b;
    if (a >= 0) {
        if (b >= 0 && sum < a) {
            DDSafeIntException::Overflow();
            return Overflow;
        }
    } else {
        if (b < 0 && sum > a) {
            DDSafeIntException::Overflow();
            return Overflow;
        }
    }
    out = sum;
    return Success;
}

// @ 0x101ae0d0 forced 0,1,2,3,4,6/5
template<> SafeIntError AdditionHelper<int, __int64, DDSafeIntException, 11>::Addition(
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
    SafeInt(T n) : value(n) {}
    SafeInt(const SafeInt &other) : value(other.value) {}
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

// Unlike the binary operators, negation and assignment do not initialize
// the output slot. On overflow only the thread-local flag is meaningful.
// @ 0x100e9100 exact
template<> Coeff Coeff::operator-() const
{
    int result;
    details::NegationHelper<int, DDSafeIntException, 1>::Negative(value, result);
    return result;
}

// @ 0x100ea650 exact
template<> Coeff Coeff::operator+(Coeff rhs) const
{
    int result = 0;
    Add::Addition(value, rhs.Value(), result);
    return result;
}

// @ 0x100eadf0 exact
template<> Coeff Coeff::operator-(Coeff rhs) const
{
    int result = 0;
    Narrow::Cast((__int64)value - rhs.Value(), result);
    return result;
}

// @ 0x100ea5d0 exact
template<> Coeff Coeff::operator*(Coeff rhs) const
{
    int result = 0;
    Mul::Multiply(value, rhs.Value(), result);
    return result;
}

template<class T, class P> template<class U>
SafeInt<T, P> &SafeInt<T, P>::operator=(const U &rhs)
{
    T result;
    details::SafeCastHelper<T, U, P, 4>::Cast(rhs, result);
    value = result;
    return *this;
}
// @ 0x100e91d0 exact
template Coeff &Coeff::operator=<__int64>(const __int64 &);

template<class T, class P> template<class U>
SafeInt<T, P> SafeInt<T, P>::operator*(U rhs) const
{
    T result = 0;
    details::MultiplicationHelper<T, U, P, 1>::Multiply(value, rhs, result);
    return result;
}
// @ 0x100e9180 exact
template Coeff Coeff::operator*<int>(int) const;

// LTCG specialized the scalar addition and subtraction calls for a step of one.
template<class T, class P> template<class U>
SafeInt<T, P> SafeInt<T, P>::operator+(U) const
{
    T result = 0;
    details::AdditionHelper<T, U, P, 6>::Addition(value, 1, result);
    return result;
}
// @ 0x100eafa0 exact
template Coeff Coeff::operator+<int>(int) const;

template<class T, class P> template<class U>
SafeInt<T, P> SafeInt<T, P>::operator-(U) const
{
    T result = 0;
    details::SafeCastHelper<T, __int64, P, 4>::Cast((__int64)value - 1, result);
    return result;
}
// @ 0x100e91a0 exact
template Coeff Coeff::operator-<int>(int) const;

template<class T, class P> template<class U>
bool SafeInt<T, P>::operator<=(U rhs) const
{
    return value <= rhs;
}
// @ 0x100ede60 exact
template bool Coeff::operator<=<int>(int) const;

// The only right operand in this build is zero.
template<class T, class P> template<class U>
bool SafeInt<T, P>::operator>=(U) const
{
    return value >= 0;
}
// @ 0x100ea5c0 exact
template bool Coeff::operator>=<int>(int) const;

template<class U, class T, class P>
bool operator<=(U lhs, SafeInt<T, P> rhs)
{
    return lhs <= rhs.Value();
}
// @ 0x100ede80 exact
template bool operator<=<int, int, DDSafeIntException>(int, Coeff);

template<class U, class T, class P>
SafeInt<T, P> operator+(U lhs, SafeInt<T, P> rhs)
{
    T result = 0;
    details::AdditionHelper<T, U, P, 6>::Addition(rhs.Value(), lhs, result);
    return result;
}
// @ 0x100e9140 exact
template Coeff operator+<int, int, DDSafeIntException>(int, Coeff);
}}
