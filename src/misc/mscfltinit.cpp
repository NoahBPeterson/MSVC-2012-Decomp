// build: ltcg /Ob1 /GS
// Computes the floating-point constants the optimizer uses: powers of two, integer limits, one, two, three, zeros and a quiet NaN.
#include "real_constant.h"
enum FPMOperation { FPM_FOLD = 0x21 };
unsigned char FPMOperationIsAllowed(FPMOperation op);
int __cdecl _FMput(s_realt *out, double value, short precision, int round);
extern "C" {
int __cdecl _FMadd(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMsub(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMmul(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMdiv(const s_realt *a, const s_realt *b, s_realt *out, int round);
int __cdecl _FMneg(const s_realt *src, s_realt *out, int round)
{
    volatile double value = src->value;
    return _FMput(out, -value, src->precision, round);
}
}
extern s_realt Flmaxsignint64, Fltwopow64, Flqnan, Flnegzeropointfive, Flnegone, Flthree, Fltwo, Flone, Flnegzero, Flzero;
// Invented: a second caller of _FMneg, so that ltcg keeps both of its pointer arguments.
int NegateCopy(const s_realt *src, s_realt *out)
{
    return _FMneg(src, out, 1);
}
// @ 0x100f36e0 forced frame align pad
void MscFltInit()
{
    s_realt value;
    value.value = 2147483648.0;
    value.precision = 4;
    _FMadd(&value, &value, &value, FPMOperationIsAllowed(FPM_FOLD));
    _FMmul(&value, &value, &Fltwopow64, FPMOperationIsAllowed(FPM_FOLD));
    value.value = 2147483648.0;
    value.precision = 4;
    _FMmul(&value, &value, &value, FPMOperationIsAllowed(FPM_FOLD));
    _FMadd(&value, &value, &Flmaxsignint64, FPMOperationIsAllowed(FPM_FOLD));
    value.value = 1.0;
    value.precision = 4;
    _FMsub(&Flmaxsignint64, &value, &Flmaxsignint64, FPMOperationIsAllowed(FPM_FOLD));
    Flzero.precision = 4;
    Flzero.value = 0.0;
    Flone.precision = 4;
    Flone.value = 1.0;
    Flnegone.precision = 4;
    Fltwo.precision = 4;
    Flnegone.value = -1.0;
    Fltwo.value = 2.0;
    Flthree.value = 3.0;
    Flthree.precision = 4;
    _FMdiv(&Flnegone, &Fltwo, &Flnegzeropointfive, FPMOperationIsAllowed(FPM_FOLD));
    _FMneg(&Flzero, &Flnegzero, FPMOperationIsAllowed(FPM_FOLD));
    ((unsigned *)&Flqnan.value)[0] = 0;
    ((unsigned *)&Flqnan.value)[1] = 0x7ff80000;
    Flqnan.precision = 8;
}
