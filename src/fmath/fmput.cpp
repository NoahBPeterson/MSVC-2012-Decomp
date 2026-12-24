// build: ltcg /Ob1
// Storing a result in the given precision (fmath.obj). The callers are in real.cpp, where the link pads the function
// because all of them have aligned frames. The original is not padded: it has its stack parameters in this order
// because it was compiled with a profile, so it stands in a file without those callers.
#include <float.h>
#include "real.h"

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

// @ 0x100f52e0 forced speed off; counts entry=1000 fill
int __cdecl _FMput(s_realt *out, double value, short precision, int round)
{
    int status = _FMcheck(&value, precision, round);
    out->value = value;
    out->precision = precision;
    return status;
}
