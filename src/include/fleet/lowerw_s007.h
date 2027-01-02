// src/include/lowerw.h as fleet session s007 wrote it; its files build with this one
// Types and external declarations used by lowerw.obj (lowering).
#pragma once
#include "tuple.h"

struct tagCORSIG;
struct tagFUNC;
struct tagMOD;
struct tagSYM;
struct tagSYMBOL;
struct tagBV;

#pragma pack(push, 1)
struct tagMOD {
    char field_0[8];
    tagMOD *field_8;                                // module passed to IMetaGetTypeSigFromToken
    char field_c[0x41];
    unsigned field_4d;                              // metadata token (unaligned in the original)
};
#pragma pack(pop)

enum CorElementType {
    CET_VOID = 1, CET_ARRAY = 0x1d, CET_END = 0
};

// ?warning@@YAXIHZZ
void __cdecl warning(unsigned, int, ...);

// ?getmem@@YIPADII@Z
char *__fastcall getmem(unsigned pool, unsigned size);

// ?IMetaGetTypeSigFromToken@@YIPAUtagCORSIG@@PAUtagMOD@@IHW4CorElementType@@@Z
tagCORSIG *__fastcall IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int, CorElementType);

// ?WvmCorsigCompressedDataSize@@YIHPAE@Z
int __fastcall WvmCorsigCompressedDataSize(unsigned char *p);

