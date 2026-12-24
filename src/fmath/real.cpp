// build: ltcg /Ob1 /O2
#include <float.h>
#include "real.h"

// Volatile temporaries reproduce the double stores and reloads that round
// the x87 operands before arithmetic and comparison.
int ReportOverflow();

// A stand-in for _FMcheck, which is in fmcheck.cpp: the link sees which registers a body leaves alone, and the original's
// _FMput was compiled without knowing that of _FMcheck. The call to a function the link cannot see hides it here too.
__declspec(noinline) int __cdecl _FMcheck(double *value, short precision, int round)
{
    if (precision == 4 && round) {
        volatile double checked = *value;
        double x = checked;
        if (!(x <= FLT_MAX && x >= -FLT_MAX))
            return ReportOverflow();
        *value = (float)x;
    }
    return 0;
}

// Its marker is in fmput.cpp.
int __cdecl _FMput(s_realt *out, double value, short precision, int round)
{
    int status = _FMcheck(&value, precision, round);
    out->value = value;
    out->precision = precision;
    return status;
}

extern "C" {
// @ 0x100f3460 forced frame align pad; counts entry=1000 fill; speed off
int __cdecl _FMneg(const s_realt *src, s_realt *out, int round)
{
    volatile double value = src->value;
    return _FMput(out, -value, src->precision, round);
}

// @ 0x1014e140 forced 0,2,3,5,6,4,1; speed off; frame align pad; order 0 3 < 1
int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// @ 0x100f3860 forced 0,2/1; speed off
int __cdecl _FMadd(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short first = a->precision, second = b->precision;
    short precision = first >= second ? first : second;
    return _FMput(out, left + right, precision, round);
}

// @ 0x100f6eb0 forced 0,2/1; speed off
int __cdecl _FMsub(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short first = a->precision, second = b->precision;
    short precision = first >= second ? first : second;
    return _FMput(out, left - right, precision, round);
}

// @ 0x100f38b0 forced 0,2/1; speed off
int __cdecl _FMmul(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short first = a->precision, second = b->precision;
    short precision = first >= second ? first : second;
    return _FMput(out, left * right, precision, round);
}

// @ 0x100f3400 forced 0,1,3,5,2,4; speed off
int __cdecl _FMdiv(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    int status = 1;
    volatile double stored = b->value;
    double divisor = stored;
    if (divisor != 0) {
        stored = a->value;
        short first = a->precision, second = b->precision;
        short precision = first >= second ? first : second;
        status = _FMput(out, stored / divisor, precision, round);
    }
    return status;
}

// The three share a type and are called through pointers as well, which keeps their arguments on the stack.
typedef int (__cdecl *RealOp)(const s_realt *, const s_realt *, s_realt *, int);
extern const RealOp RealOps[] = { _FMadd, _FMsub, _FMmul, _FMdiv };
}
