// build: ltcg /GS /Ob1
// @ 0x101afb30 open 92% regalloc: with `frame align pad; reg _v$2 edx; spill _t$GSCopy$1` only three instructions and the block order differ: the original stores the high half of the value to the spill slot at -0x2c in the three narrow cases, where nothing reads it. Tried: a union, pointer, helper, volatile and accessor for the value, the store before the switch, spill/prio/reg of its parts
#include "tuple.h"
#include "real_constant.h"

// The conversions of fmath.obj: the link lets them take their arguments in registers.
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" __declspec(noinline) int __cdecl _FMrt_r8(const s_realt *src, double *out)
{
    *out = src->value;
    return 0;
}
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
Tuple *__fastcall MscMakeVectorConstTuple(TupleType type, unsigned char *bytes);

struct IntConstTuple {
    char field_0[0x28];
    __int64 ival;
};

Tuple *__fastcall MscMakeRepConstTuple(Tuple *t, TupleType type, TupleType elem)
{
    union {
        unsigned char b[0x20];
        unsigned short w[0x10];
        unsigned d[8];
        unsigned __int64 q[4];
        float f[8];
        double dbl[4];
    } v;
    TupleType ty = type;
    TupleType es = elem;
    int count = (int)(ty.bits & 0xfff) / (int)(es.bits & 0xfff);

    if (t->kind == 8) {
        if ((es.bits & 0xfff) == 4) {
            _FMrt_r4((s_realt *)((char *)t + 0x24), v.f);
            for (int i = 1; i < count; i++)
                v.f[i] = v.f[0];
        } else {
            _FMrt_r8((s_realt *)((char *)t + 0x24), v.dbl);
            for (int i = 1; i < count; i++)
                v.dbl[i] = v.dbl[0];
        }
    } else {
        __int64 val = ((IntConstTuple *)t)->ival;
        int i = 1;
        switch (es.bits & 0xfff) {
        case 1:
            v.b[0] = (char)val;
            for (; i < count; i++)
                v.b[i] = v.b[0];
            break;
        case 2:
            v.w[0] = (short)val;
            for (; i < count; i++)
                v.w[i] = v.w[0];
            break;
        case 4:
            v.d[0] = (int)val;
            for (; i < count; i++)
                v.d[i] = v.d[0];
            break;
        default:
            v.q[0] = val;
            for (; i < count; i++)
                v.q[i] = v.q[0];
            break;
        }
    }
    return MscMakeVectorConstTuple(ty, v.b);
}
