#include "tuple.h"

struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *root, *nextEquiv;
    char field_14[12];
    int reg, size, offset;
    char field_2c[0x38];
};
extern const TupleType g_103ea52c;    // 0xd020 (initializers_lane14.cpp)
extern __declspec(thread) tagSYM *tls_113f4;

// @ 0x10066c50 forced 0,1,5,6,7,8,10,9,2,3/4
tagSYM *RegGetSubReg(tagSYM *sym, int size, int offset)
{
    // A required part must be in the chain, unlike RegGetSubRegIfCan.
    const unsigned baseMask = 0x1f000;
    if ((sym->type.bits == g_103ea52c.bits ||
         ((sym->type.bits & baseMask) == 0xd000 && (unsigned short)(sym->type.bits & 0xfff) <= 16)) &&
        size <= 32)
        sym = &tls_113f4[sym->reg + 16];
    for (tagSYM *sub = sym->root; ; sub = sub->nextEquiv)
        if (size == sub->size && offset == sub->offset && !((sub->type.bits ^ sym->type.bits) & baseMask))
            return sub;
}
