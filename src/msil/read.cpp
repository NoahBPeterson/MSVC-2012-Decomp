// MSIL byte-code readers: turn immediate operands into literal tuples.
#include "msil.h"
#include "context.h"

struct s_realt { double value; };

// @ 0x10200650 exact
Tuple *__fastcall MSILReadU4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa1a4.type, *(unsigned *)*pp);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffa90 exact
Tuple *__fastcall MSILReadI1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa184.type, *(signed char *)*pp);
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x102005b0 exact
Tuple *__fastcall MSILReadU1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa1a4.type, **pp);
    // The byte is consumed even when no tuple is made.
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x101ffae0 exact
Tuple *__fastcall MSILReadI4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa184.type, *(int *)*pp);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffb30 exact
Tuple *__fastcall MSILReadI8(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa190.type, *(__int64 *)*pp);
    *counter -= 8;
    *pp += 8;
    return t;
}

// @ 0x10200600 exact
Tuple *__fastcall MSILReadU2(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    CContext *state = &tlsContext;
    Tuple *t = 0;
    if (!state->noConsts)
        t = Tuple::MakeIntConst(g_103fa1a4.type, *(unsigned short *)*pp);
    *counter -= 2;
    *pp += 2;
    return t;
}

extern s_realt *__fastcall FMr4_rt(s_realt *, float *);
extern s_realt *__fastcall FMr8_rt(s_realt *, double *);
