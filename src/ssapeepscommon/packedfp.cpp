// build: ltcg /Ob1 /GS
// Folding a packed floating-point operation whose operands are vector constants.
#include "ssa.h"
#include "real_constant.h"

union tagYMMVALTYPE { unsigned char bytes[64]; unsigned int words[16]; };

extern "C" int __cdecl _FMadd(const s_realt *, const s_realt *, s_realt *, int);
extern "C" int __cdecl _FMsub(const s_realt *, const s_realt *, s_realt *, int);
extern "C" int __cdecl _FMmul(const s_realt *, const s_realt *, s_realt *, int);
extern "C" int __cdecl _FMdiv(const s_realt *, const s_realt *, s_realt *, int);

// The conversion body from fmath/real.cpp lets the whole-program link select the register convention.
int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)value;
    return _FMcheck(&value, 4, 1);
}

// Computes the elements of result from those of first and second with the operation of t.
// Returns the number of elements whose operation raised an exception; the result is good only when it is 0.
// @ 0x1021fbc0 forced frame align pad; spill t385
int __fastcall PpSsaPackedFpConstFold(Tuple *t, tagYMMVALTYPE *result, tagYMMVALTYPE *first, tagYMMVALTYPE *second)
{
    int (__cdecl *op)(const s_realt *, const s_realt *, s_realt *, int);
    int raised;
    int elementSize;
    int count;
    int i;
    int size = t->type.ShortSize();
    unsigned long opcode = t->opcode_u32;

    switch (opcode) {
    case 4: case 5: case 0x2d6: case 0x2d7:
        op = _FMadd;
        break;
    case 0x29f: case 0x2a0: case 0x3dc: case 0x3dd:
        op = _FMsub;
        break;
    case 0x164: case 0x165: case 0x347: case 0x348:
        op = _FMmul;
        break;
    case 0x77: case 0x78: case 0x309: case 0x30a:
        op = _FMdiv;
        break;
    default:
        __assume(0);
    }
    switch (opcode) {
    case 4: case 0x77: case 0x164: case 0x29f: case 0x2d6: case 0x309: case 0x347: case 0x3dc:
        elementSize = 8;
        break;
    case 5: case 0x78: case 0x165: case 0x2a0: case 0x2d7: case 0x30a: case 0x348: case 0x3dd:
        elementSize = 4;
        break;
    default:
        __assume(0);
    }

    count = size / elementSize;
    raised = 0;
    for (i = 0; i < count; ++i) {
        s_realt v[3];                   // the result, then the two operands
        if (elementSize != 4) {
            v[1].value = ((double *)first)[i];
            v[1].precision = 8;
            v[2].value = ((double *)second)[i];
            v[2].precision = 8;
            raised += op(&v[1], &v[2], &v[0], 1);
            if (!raised)
                ((double *)result)[i] = v[0].value;
        } else {
            v[1].value = ((float *)first)[i];
            v[1].precision = 4;
            v[2].value = ((float *)second)[i];
            v[2].precision = 4;
            raised += op(&v[1], &v[2], &v[0], 1);
            if (!raised)
                _FMrt_r4(&v[0], (float *)result + i);
        }
    }
    return raised;
}
