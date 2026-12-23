// MSIL byte-code readers: turn immediate operands into literal tuples.
#include "msil.h"

struct FlagStruct { char pad[0x129a8]; unsigned field; };
struct Wrapper { __int64 pad; FlagStruct flags; };
extern __declspec(thread) Wrapper tls_wrapper;
struct s_realt { double value; };

// The thread block's state struct starts at +8 in the block; materialising its
// address in a local keeps the compiler's add of 8 separate from the field offset.
struct TlsState {
    char pad0[0xdc98];
    int nullValue;                                    // +0xdc98
    char pad1[0x129a8 - 0xdc9c];
    int constCache;                                   // +0x129a8
};
extern __declspec(thread) unsigned char tls_0[0x129b0];

// @ 0x10200650 exact
Tuple *__fastcall MSILReadU4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa1a4.type, *(unsigned *)*pp);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffa90 exact
Tuple *__fastcall MSILReadI1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa184.type, *(signed char *)*pp);
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x102005b0 exact
Tuple *__fastcall MSILReadU1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa1a4.type, **pp);
    // The byte is consumed even when no tuple is made.
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x101ffae0 exact
Tuple *__fastcall MSILReadI4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa184.type, *(int *)*pp);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffb30 exact
Tuple *__fastcall MSILReadI8(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa190.type, *(__int64 *)*pp);
    *counter -= 8;
    *pp += 8;
    return t;
}

// @ 0x10200600 exact
Tuple *__fastcall MSILReadU2(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa1a4.type, *(unsigned short *)*pp);
    *counter -= 2;
    *pp += 2;
    return t;
}

extern s_realt *__fastcall FMr4_rt(s_realt *, float *);
extern s_realt *__fastcall FMr8_rt(s_realt *, double *);
