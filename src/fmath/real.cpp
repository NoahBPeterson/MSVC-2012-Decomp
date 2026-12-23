// build: ltcg /Ob1
#include <float.h>
#include "real.h"

// Volatile temporaries reproduce the double stores and reloads that round
// the x87 operands before arithmetic and comparison.
// @ 0x100f5330 open frame: layout 0,1,2,3,6,7/4,5 leaves only the float spill at ebp-4 instead of the reused argument at ebp+8
int __cdecl _FMcheck(double *value, short precision, int round)
{
    int overflow = 0;
    if (precision == 4 && round) {
        if (!(*value <= FLT_MAX && *value >= -FLT_MAX)) {
            // Unordered comparisons take this path too. NaNs still narrow.
            volatile double checked = *value;
            double x = checked;
            if (x == x)
                overflow = 1;
        }
        if (!overflow) {
            float narrowed = (float)*value;
            *value = narrowed;
        }
    }
    return overflow;
}

// @ 0x100f52e0 open other: LTCG places value before round on the stack and keeps precision in edx across _FMcheck
int __cdecl _FMput(s_realt *out, double value, short precision, int round)
{
    int status = _FMcheck(&value, precision, round);
    out->value = value;
    out->precision = precision;
    return status;
}

extern "C" {
int __cdecl _FMrt_r4(const s_realt *src, float *out);

// @ 0x101afc50 open frame: the float occupies a four-byte frame instead of the original twelve bytes, and edi is saved only on the narrowing path
int __cdecl _FMrt_trunc(s_realt *src, int precision)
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

// @ 0x100f3460 forced frame align pad; counts entry=1000 fill; speed off
int __cdecl _FMneg(const s_realt *src, s_realt *out, int round)
{
    volatile double value = src->value;
    return _FMput(out, -value, src->precision, round);
}

// @ 0x1014e140 open regalloc: the relation occupies ecx instead of eax, spilling the mask to esi; both double slots are four bytes higher
int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    return (mask & relation) != 0;
}

// @ 0x100f3860 open other: LTCG passes both inputs in registers rather than on the stack and omits the eight-byte frame alignment
int __cdecl _FMadd(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short precision = a->precision < b->precision ? b->precision : a->precision;
    return _FMput(out, left + right, precision, round);
}

// @ 0x100f6eb0 open other: as for addition, the input pointers arrive in ecx and edx and the frame is not realigned
int __cdecl _FMsub(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short precision = a->precision < b->precision ? b->precision : a->precision;
    return _FMput(out, left - right, precision, round);
}

// @ 0x100f38b0 open other: as for addition, LTCG changes the input convention and omits stack realignment
int __cdecl _FMmul(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    volatile double left = a->value, right = b->value;
    short precision = a->precision < b->precision ? b->precision : a->precision;
    return _FMput(out, left * right, precision, round);
}

// @ 0x100f3400 open frame: the original reuses one aligned double slot for both operands and reads the pointers from the stack
int __cdecl _FMdiv(const s_realt *a, const s_realt *b, s_realt *out, int round)
{
    int status = 1;
    volatile double stored = b->value;
    double divisor = stored;
    if (divisor != 0) {
        volatile double dividend = a->value;
        short precision = a->precision < b->precision ? b->precision : a->precision;
        status = _FMput(out, dividend / divisor, precision, round);
    }
    return status;
}
}
