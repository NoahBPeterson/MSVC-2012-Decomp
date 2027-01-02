// build: ltcg /Ob1 /GS
// Reads an eight-byte float operand into a float constant tuple.
#include "real_constant.h"
#include "tuple.h"
#include "context.h"
struct tagCILMETASCOPE;

extern TupleType g_103fa198;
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
// @ 0x102003e0 forced frame align on
Tuple *MSILReadR8(tagCILMETASCOPE *scope, unsigned char **pp, unsigned *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts) {
        double value = *(double *)*pp;
        s_realt real;
        _FMr8_rt(&value, &real);
        t = Tuple::MakeFloatConst(g_103fa198, &real);
    }
    *counter -= 8;
    *pp += 8;
    return t;
}
