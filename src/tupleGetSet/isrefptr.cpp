#include "tuple.h"
struct tagSYM {
    char field_0[0x31];
    unsigned char flags_31;
};

// 1 when the operand holds a reference-counted pointer: marked itself, or through its symbol.
// @ 0x1008d2a0 exact
unsigned char Tuple::get_isRefPtr()
{
    if (flags_e & 2)
        return 1;
    return ((1 << kind) & 0xe) && (sym->flags_31 & 1);
}
