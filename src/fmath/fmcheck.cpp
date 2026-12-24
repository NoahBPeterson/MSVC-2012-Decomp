// build: ltcg /Ob1
// Narrowing to float (fmath.obj). The callers are here so that the link passes _FMcheck's arguments in registers.
#include <float.h>
#include "real.h"

// @ 0x100f5330 forced 0,1,2,3,6,7/4,5; speed off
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
            float &narrowed = *(float *)&round; // the original narrows in the slot of the argument it is done with
            narrowed = (float)*value;
            *value = narrowed;
        }
    }
    return overflow;
}

// A second caller, so that the link keeps precision and round as parameters and does not fold the constants of _FMrt_r4.
int __cdecl _FMput(s_realt *out, double value, short precision, int round)
{
    int status = _FMcheck(&value, precision, round);
    out->value = value;
    out->precision = precision;
    return status;
}

extern "C" {
// Its marker is in fmrt_r4.cpp.
int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}

// @ 0x101afc50 forced 0,1,4,2,3; shrinkwrap off
int __cdecl _FMrt_trunc(s_realt *src, int precision)
{
    int status = 0;
    if (precision == 8)
        src->precision = 8;
    else if (precision == 4) {
        // Twelve bytes, of which the middle four are used: the original's frame has this size and place.
        // What the other two words were is not known.
        float slots[3];
        float &value = slots[1];
        status = _FMrt_r4(src, &value);
        src->value = value;
        src->precision = 4;
    }
    return status;
}
}
