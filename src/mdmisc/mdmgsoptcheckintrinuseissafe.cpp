// Says whether an intrinsic that the stack-cookie optimization sees reads its buffer safely.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// @ 0x101aef20 forced 0,1,2,17,18/3,4,5,6,7,8,9,10,11,12,13,14,15,16
int MdmGSOptCheckIntrinUseIsSafe(Tuple *t)
{
    Tuple *def;
    switch ((int)t->intrinNum) {
    case 0x206: case 0x207: case 0x208: case 0x209: case 0x20a:
    case 0x2b1: case 0x2b2: case 0x2b3: case 0x2b4: case 0x2b5: case 0x2b6: case 0x2b7:
    case 0x31a: case 0x31b: case 0x31c:
    case 0x5ee:
    case 0x7b8:
        def = t->src->sym->def->src;
        if (1 << def->kind & 0x18 && def->sym->field_24 >= 0x10)
            return 1;
        break;
    case 0x31d:
        def = t->src->next->next->sym->def->src;
        if (1 << def->kind & 0x18 && def->sym->field_24 >= 0x10)
            return 1;
        break;
    }
    return 0;
}
