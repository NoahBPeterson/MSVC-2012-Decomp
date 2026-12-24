// build: ltcg /Ob1 /GS
// @ 0x10150b40 open 95% regalloc: with a `Tuple *__restrict constant` and `switch (size) { case 4: default: }` for the reals (94% without forcing), frame align on and the original's block order (layout 0,1,2,3,4,5,6,7,8,9,13,14,15,16,21,22,23,24,17,20,10,11,12,18,19) 5 of 420 bytes differ: the original reloads n into eax after the double case too, so n's register range ends before that block there. Copying the double as an `__int64` gives that reload, but moves the 8 bytes through eax. `#pragma fenv_access(on)` gives the double's trip through the stack without `volatile`, also through the `value` union, but not that reload. Tried without success: a guessed profile, __assume, the integer branch first, case 8 beside default, a struct copy or a helper for the real, barriers, a used return value, priorities of n, size and the countdown, each copyprop site off. Subtracting switches (`size - 4`) keep a lea; a volatile home for n joins the two copies of n at the loop entry
// CgiMMCombineConstantArgs: packs the constant arguments of an intrinsic call into one vector constant.
#include "tuple.h"
#include <string.h>
#pragma intrinsic(memset)

Tuple *CgiGetConstArg(Tuple *, Tuple *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
struct s_realt {
    double value;
    short precision;
};
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)  // here so that the link passes its arguments in registers
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}

#pragma pack(push, 4)
struct FloatConst { char field_0[0x24]; double value; };
struct IntConst { char field_0[0x28]; __int64 value; };
#pragma pack(pop)
union Value { __int64 integer; double real; };

static __forceinline int _FMrt_r8(const s_realt *src, double *out)
{
    double value = src->value;
    *out = (volatile double &)value;
    return 0;
}
void CgiMMCombineConstantArgs(Tuple *t, int n, Tuple **const args, int inOrder)
{
    TupleType type = t->type;
    Tuple *constants[32];
    int i;

    for (i = 0; i < n; i++)
        constants[i] = CgiGetConstArg(t, args[i]);
    int size = (unsigned short)args[0]->type.bits & 0xfff;
    union {
        unsigned char bytes[32];
        unsigned short words[16];
        unsigned dwords[8];
        float floats[8];
        double doubles[4];
        __int64 qwords[4];
    } vector;
    memset(&vector, 0, sizeof vector);
    Value value;
    for (i = 0; i < n; i++) {
        Tuple *constant = constants[i];
        if (constant) {
            int k = inOrder ? i : n - i - 1;
            if (constant->kind == 8) {
                if (size == 4) {
                    _FMrt_r4((s_realt *)&((FloatConst *)constant)->value, &vector.floats[k]);
                } else {
                    _FMrt_r8((s_realt *)&((FloatConst *)constant)->value, &vector.doubles[k]);
                }
            } else {
                switch (size) {
                case 1: value.integer = ((IntConst *)constant)->value; vector.bytes[k] = (unsigned char)value.integer; break;
                case 2: value.integer = ((IntConst *)constant)->value; vector.words[k] = (unsigned short)value.integer; break;
                case 4: value.integer = ((IntConst *)constant)->value; vector.dwords[k] = (unsigned)value.integer; break;
                default: value.integer = ((IntConst *)constant)->value; vector.qwords[k] = value.integer; break;
                }
            }
        }
    }
    Tuple *result = MscMakeVectorConstTuple(type, vector.bytes);
    t->opcode = MapOpcode(LoMoveOpcode(type));
    Tuple::AppendSrc(t, result);
}
