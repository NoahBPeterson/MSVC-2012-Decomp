// build: ltcg /Ob1 /GS
// Reads a four-byte float operand into a float constant tuple.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8;
    short precision;
};
#pragma pack(pop)
struct tagCILMETASCOPE;

extern TupleType g_103fa194;
extern "C" {
__declspec(noinline) int __cdecl _FMr4_rt(const float *src, s_realt *out)
{
    out->value = *src;
    out->precision = 4;
    return 0;
}
__declspec(noinline) int __cdecl _FMr8_rt(const double *src, s_realt *out)
{
    out->value = *src;
    out->precision = 8;
    return 0;
}
}
// @ 0x10200360 exact
Tuple *MSILReadR4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts) {
        float value = *(float *)*pp;
        s_realt real;
        _FMr4_rt(&value, &real);
        t = Tuple::MakeFloatConst(g_103fa194, &real);
    }
    *counter -= 4;
    *pp += 4;
    return t;
}
