// build: ltcg /Ob1 /GS
#include "real_tuple.h"

extern int security_cookie;
void __fastcall FMrt_r4(const s_realt *src, float *out);
void __fastcall FMr4_rt(const float *src, s_realt *out);
void __fastcall FMrt_r8(const s_realt *src, double *out);
void __fastcall FMr8_rt(const double *src, s_realt *out);

// Can the double constant be narrowed to a single without changing its value? If so, *out gets the rounded real.
// @ 0x100f70c0 open 94% frame: local slots are placed differently (original puts the copy lowest, single and wide overlap) and the success block sits after the epilogue
unsigned char __fastcall OptDoubleConstCanMakeSingle(Tuple *tuple, s_realt *out)
{
    s_realt rounded;
    s_realt back;
    float single;
    double wide;
    s_realt original;
    if (tuple->real.value > -3.4028234663852886e+38 && tuple->real.value < 3.4028234663852886e+38) {
        original = tuple->real;
        FMrt_r4(&original, &single);
        FMr4_rt(&single, &rounded);
        FMrt_r8(&rounded, &wide);
        FMr8_rt(&wide, &back);
        if (back.value != original.value)
            return 0;
        *out = rounded;
        return 1;
    }
    return 0;
}
