// "Two definitions, two uses" predicate, SSA peepholes.
#include "tuple.h"
struct tagSYM;

struct tagSYMBOL {
    char pad_0[8];
    unsigned char kind;                             // 0x08
    char pad_9[0x0f];                               // 0x09..0x17
    int field_18;                                   // 0x18
    char pad_1c[0x24];                              // 0x1c..0x3f
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
};

struct tagSYM {
    char pad_0[0xc];
    tagSYMBOL *sym;                                 // 0x0c
};


// @ 0x101a4c20 forced 0,2,3,4,5,7,8,6,1
int __fastcall PpIsTwoDTwoU(Tuple *t)
{
    int r = 1;
    if (!((1 << t->kind) & 6))
        return 0;
    tagSYMBOL *s = t->sym->sym;
    if (s->kind != 3 || s->field_18 != 0 || s->field_40 != 2 || s->field_44 != 2)
        r = 0;
    return r;
}
