// build: ltcg /Ob1 /GS
// @ 0x10150b40 forced 0,1,2,3,4,5,6,7,8,9,13,14,15,16,21,22,23,24,25,17,20,10,12,11,18,19; frame align on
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
// The original stores a copied double and reads it back; c2 forwards the store without this.
#pragma fenv_access(on)
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)  // here so that the link passes its arguments in registers
{
    double value = src->value;
    *out = (float)value;
    return _FMcheck(&value, 4, 1);
}

#pragma pack(push, 4)
struct FloatConst { char field_0[0x24]; double value; };
struct IntConst { char field_0[0x28]; __int64 value; };
#pragma pack(pop)
union Value { __int64 integer; double real; };

static __forceinline int _FMrt_r8(const s_realt *src, double *out)
{
    *out = src->value;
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
        Tuple *__restrict constant = constants[i];  // the stores to vector do not change the constant
        if (constant) {
            int k = inOrder ? i : n - i - 1;
            int kind = constant->kind;  // a value of its own: it takes a register, and n is loaded again after it
            if (kind == 8) {
                if (size == 4) {
                    _FMrt_r4((s_realt *)&((FloatConst *)constant)->value, &vector.floats[k]);
                } else {
                    _FMrt_r8((s_realt *)&((FloatConst *)constant)->value, &value.real);
                    vector.doubles[k] = value.real;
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
