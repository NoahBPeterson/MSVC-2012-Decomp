#pragma once
#include "tuple.h"
#pragma pack(push, 4)
#include "real_constant.h"
#pragma pack(pop)

// The conversion body from fmath/real.cpp lets LTCG select the register convention.
int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
