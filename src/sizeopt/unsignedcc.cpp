// Recognising unsigned condition codes in the late size optimiser.
#include "tuple.h"

extern const unsigned char TupCCUnsigned[];

// @ 0x101aa370 forced 0,1,3,2
int __fastcall SzoUnsignedCC(Tuple *t)
{
    unsigned char cc;
    switch (t->kind - 0x10) {
    case 0:
        cc = *(unsigned char *)&t->field_3c;
        break;
    default:
        cc = t->condition & 0x1f;
    }
    return cc == TupCCUnsigned[cc];
}
