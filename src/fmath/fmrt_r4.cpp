// build: ltcg /Ob1
// Float narrowing helper (fmath.obj): linked with _FMcheck so LTCG uses (ecx, edx, stack) and cleans with pop ecx.
#include "real_constant.h"

// Stand-in for _FMcheck whose calling convention (ecx, edx, stack) and ecx clobber match c2.dll's call site.
__declspec(noinline) int __cdecl _FMcheck(double *value, short precision, int round)
{
    int overflow = 0;
    if (precision == 4 && round) {
        double *p = value;
        do {
            float narrowed = (float)*p;
            *p = narrowed;
            p++;
            overflow++;
        } while (overflow < round);
    }
    return overflow;
}

// Second caller so LTCG keeps precision and round as parameters instead of folding constants from _FMrt_r4.
int __cdecl _FMput(s_realt *out, double value, short precision, int round)
{
    int status = _FMcheck(&value, precision, round);
    out->value = value;
    out->field_8 = precision;
    return status;
}

extern "C" {
// @ 0x100f5310 exact
int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
}
