// Tuple layout as used by the SSA peepholes. Offsets are read off 17.00.61030.
#pragma once
#include "tuple.h"

struct tagSYM;
struct tagBV;
struct TupleType;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

struct SsaRegister {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    unsigned number;
};


unsigned char FbvTestBit(tagBV *, unsigned long);
int __fastcall MscIsTupCopy(Tuple *, int);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall ItfTotalInterf(Tuple *, Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
