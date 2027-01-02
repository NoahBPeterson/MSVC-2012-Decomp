// Reset the high-zero counts of the leaves below a tuple.
#include "tuple.h"

struct Sym {
    char filler_0[0xc];             // 0x0
    Sym *field_c;                   // 0xc
    Sym *field_10;                  // 0x10
    char filler_14[0x10];           // 0x14..0x23
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    char filler_2c[0xc];            // 0x2c..0x37
    unsigned char field_38;         // 0x38
};

// @ 0x10141ef0 forced 0,1,2,3,5,6,7,4
void __fastcall SzoResetLeafHiZero(Tuple *t)
{
    Sym *sym = (Sym *)t->field_24;
    Sym *leaf = sym->field_c;
    int zeros = leaf->field_38;
    int *at = &leaf->field_24;
    Sym *p = leaf;
    do {
        int diff = *at - p->field_24;
        if (!p->field_28 && diff >= 0) {
            int n = zeros - diff * 8;
            p->field_38 = (unsigned char)(n > 0 ? n : 0);
        }
        p = p->field_10;
    } while (p);
}
