// msil.obj constant generators and RVA helpers.
#include "tuple.h"

struct tagCILMETASCOPE;
struct RVAMapStruct;

extern TupleType g_103fa184;
extern void *g_103fa16c;
extern int g_103fa170;

struct TlsState {
    char field_0[8];
    char field_8[0xdc98];
    int nullValue;
    char field_dc9c[0x129a8 - 0xdc9c];
    int constCache;
};
extern __declspec(thread) TlsState tls_state;

// The constant generators reach the const-cache flag through the thread
// block + 8, as in msil/read.cpp; materialising that pointer keeps the
// add of 8 separate from the field offset, as in the original.
struct TlsBlock {
    char pad0[0xdc98];
    int nullValue;                                    // +0xdc98
    char pad1[0x129a8 - 0xdc9c];
    int constCache;                                   // +0x129a8
};
extern __declspec(thread) unsigned char tls_0[0x129b0];

// @ 0x101fd5c0 exact
Tuple *__fastcall MSILGenConst0(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 0);
    return 0;
}

// @ 0x101fd600 exact
Tuple *__fastcall MSILGenConst1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 1);
    return 0;
}

// @ 0x101fd640 exact
Tuple *__fastcall MSILGenConst2(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 2);
    return 0;
}

// @ 0x101fd680 exact
Tuple *__fastcall MSILGenConst3(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 3);
    return 0;
}

// @ 0x101fd6c0 exact
Tuple *__fastcall MSILGenConst4(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 4);
    return 0;
}

// @ 0x101fd700 exact
Tuple *__fastcall MSILGenConst5(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 5);
    return 0;
}

// @ 0x101fd740 exact
Tuple *__fastcall MSILGenConst6(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 6);
    return 0;
}

// @ 0x101fd780 exact
Tuple *__fastcall MSILGenConst7(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 7);
    return 0;
}

// @ 0x101fd7c0 exact
Tuple *__fastcall MSILGenConst8(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, 8);
    return 0;
}

// @ 0x101fd800 exact
Tuple *__fastcall MSILGenConstM1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    TlsBlock *state = (TlsBlock *)(tls_0 + 8);
    if (!state->constCache)
        return Tuple::MakeIntConst(*(TupleType *)&g_103fa184.bits, -1);
    return 0;
}
