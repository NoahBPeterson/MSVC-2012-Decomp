// In a common block, the symbol offsets are directly comparable. Across
// blocks, adjust both for the location assigned to their enclosing block.
#include "internal.h"
#include "context.h"

static __forceinline int location(tagSYM *sym)
{
    tagSYM *block = sym->field_c;
    int base = sym->byte_8 == 3 ? block->field_2c : ((tagSYM *)block->field_4)->field_18;
    return sym->field_28 - block->field_28 + base;
}

// @ 0x100e4610 forced 0,1,2,3,25,7,8,9,4,5,6,10,14,16,17,19,20,21,23,24,11,12,13,22,18,15; cse L17#2 off; reg _base$1#1 ebx; prio _base$1#1 first; reg _block$1 ecx; reg t305 eax
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b)
{
    if (a->field_c == b->field_c) {
        if (a->field_28 <= b->field_28 &&
            a->field_24 + a->field_28 >= b->field_24 + b->field_28)
            return 1;
        return 0;
    }
    if (!((unsigned &)tlsContext.stacked))
        return 0;
    unsigned char ka = a->byte_8;
    if (ka != 4 && ka != 3 && ka != 5 && ka != 6)
        return 0;
    unsigned char kb = b->byte_8;
    if (kb != 4 && kb != 5 && kb != 3 && kb != 6)
        return 0;
    int offa = location(a);
    int offb = location(b);
    return offa <= offb && b->field_24 + offb <= a->field_24 + offa;
}

// @ 0x100e50f0 forced 0,6,7,8,9,10,5,26,1,2,11,15,17,18,20,21,22,24,25,3,4,12,13,14,19,16,23
int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b)
{
    if (a->field_c == b->field_c) {
        if (a == b)
            return 1;
        return a->field_28 < b->field_24 + b->field_28 &&
               b->field_28 < a->field_24 + a->field_28;
    }
    if (!((unsigned &)tlsContext.stacked))
        return 0;
    unsigned char ka = a->byte_8;
    if (ka != 4 && ka != 3 && ka != 5 && ka != 6)
        return 0;
    unsigned char kb = b->byte_8;
    if (kb != 4 && kb != 3 && kb != 5 && kb != 6)
        return 0;
    int offa = location(a);
    int offb = location(b);
    return offa < b->field_24 + offb && offb < a->field_24 + offa;
}
