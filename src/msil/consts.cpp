// msil.obj constant generators and RVA helpers.
#include "tuple.h"
#include "context.h"

struct tagCILMETASCOPE;
struct RVAMapStruct;

extern TupleType g_103fa184;
extern void *g_103fa16c;
extern int g_103fa170;

// @ 0x101fd5c0 exact
Tuple *__fastcall MSILGenConst0(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 0);
    return 0;
}

// @ 0x101fd600 exact
Tuple *__fastcall MSILGenConst1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 1);
    return 0;
}

// @ 0x101fd640 exact
Tuple *__fastcall MSILGenConst2(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 2);
    return 0;
}

// @ 0x101fd680 exact
Tuple *__fastcall MSILGenConst3(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 3);
    return 0;
}

// @ 0x101fd6c0 exact
Tuple *__fastcall MSILGenConst4(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 4);
    return 0;
}

// @ 0x101fd700 exact
Tuple *__fastcall MSILGenConst5(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 5);
    return 0;
}

// @ 0x101fd740 exact
Tuple *__fastcall MSILGenConst6(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 6);
    return 0;
}

// @ 0x101fd780 exact
Tuple *__fastcall MSILGenConst7(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 7);
    return 0;
}

// @ 0x101fd7c0 exact
Tuple *__fastcall MSILGenConst8(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 8);
    return 0;
}

// @ 0x101fd800 exact
Tuple *__fastcall MSILGenConstM1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    CContext *state = &tlsContext;
    if (!state->noConsts)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, -1);
    return 0;
}
