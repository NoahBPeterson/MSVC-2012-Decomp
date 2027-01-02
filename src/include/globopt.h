// Structures and helpers shared by the global-optimisation functions.
#pragma once
#include "fesymbol.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"

#pragma pack(push, 1)
struct tagCORSIG {
    unsigned char field_0[0x20];
    unsigned field_20;
    unsigned char field_24[0x31];
    void *field_55;
};

#pragma pack(pop)

#pragma pack(push, 1)

struct tagWcstr {
    void *field_0;
    void *field_4;
};
#pragma pack(pop)

struct tagWcsData {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned short field_c;
    unsigned short field_e;
    unsigned short field_10;
    unsigned short field_12;
    unsigned short field_14;
    unsigned short field_16;
    unsigned short field_18;
    unsigned field_1a;
};

int SsrIsInConst(tagSYMBOL *sym);
void GoptUnlinkAndFreeArgs(Tuple *t);
void GoptRemove(Tuple *t);

unsigned char WvmSymRequiresIndir(tagSYM *sym);


Tuple *FindPrevLabelOrInstrBB(Tuple *t);
int ItfKilledInRange(Tuple *a, Tuple *b, void *c);
Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a,
                    void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
unsigned char GoptCopyPropagation(Tuple *t);
void TupleFree(Tuple *t);
