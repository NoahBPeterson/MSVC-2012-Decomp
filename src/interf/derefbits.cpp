// Setting dereference bits over a symbol chain.
#include "internal.h"

void FbvSetBit(tagBV *, unsigned long);

// @ 0x101a86a0 forced 0,12,11,13/1,2,3,4,5,6,7,8,9,10; shrinkwrap off; reg bv edi; reg level ebx
void __fastcall SetDerefSymBits(tagSYM *sym, tagBV *bv, int a, int b)
{
    int level;
    if (a < 0 || (level = sym->offset) < 0) {
        while (sym) {
            FbvSetBit(bv, (unsigned long)sym->field_3c);
            sym = (tagSYM *)sym->field_10;
        }
    } else if (!b) {
        FbvSetBit(bv, (unsigned long)sym->field_3c);
    } else {
        a = level + b;
        for (sym = (tagSYM *)sym->root->field_10; sym; sym = (tagSYM *)sym->field_10)
            if (sym->offset >= level && sym->offset < a)
                FbvSetBit(bv, (unsigned long)sym->field_3c);
    }
}
