// build: /GS ltcg
// OptDoubleConstCanMakeSingle from optimize.obj: can the double constant of a tuple be narrowed
// to a single-precision float without loss?
#include "pool.h"
#include <float.h>

extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}

#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8;
    short precision;                // 0x0a
};

class Tuple {
public:
    char field_0[0x24];
    s_realt real;
};
#pragma pack(pop)

// The conversions of fmath.obj (src/fmath/convert.cpp, fmrt_r4.cpp). They are __cdecl by their names; the link sees
// their bodies and passes the arguments in registers. The two that fill in an s_realt hand it on to _FMcheck here, which
// theirs do not: only then does /GS keep the two results next to a cookie, as the original does (and not the copy).
extern "C" {
int __cdecl _FMcheck(double *, short, int);
__declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
__declspec(noinline) int __cdecl _FMr4_rt(const float *src, s_realt *out)
{
    out->value = *src;
    out->precision = 4;
    return _FMcheck(&out->value, 1, 1);
}
__declspec(noinline) int __cdecl _FMrt_r8(const s_realt *src, double *out)
{
    *out = src->value;
    return 0;
}
__declspec(noinline) int __cdecl _FMr8_rt(const double *src, s_realt *out)
{
    out->value = *src;
    out->precision = 8;
    return _FMcheck(&out->value, 1, 1);
}
}

// @ 0x100f70c0 forced 0,1,2,4,5,3; frame align pad
unsigned char __fastcall OptDoubleConstCanMakeSingle(Tuple *t, s_realt *out)
{
    if (t->real.value > -FLT_MAX && t->real.value < FLT_MAX) {
        s_realt narrowed;
        s_realt roundtrip;
        s_realt original = t->real;
        {
            float single;
            _FMrt_r4(&original, &single);
            _FMr4_rt(&single, &narrowed);
        }
        {
            double widened;
            _FMrt_r8(&narrowed, &widened);
            _FMr8_rt(&widened, &roundtrip);
        }
        if (roundtrip.value == original.value) {
            *out = narrowed;
            return 1;
        }
    }
    return 0;
}
