// Queries about where a register is still used.
#include "regasg.h"

// Does a later tuple still use a register of the same class in a different way?
// @ 0x101e40a0 exact
int __fastcall RegUsedAgain(Tuple *t)
{
    int cls = ((tagSYM *)t->field_28)->field_c_int;
    while (t = t->next) {
        if (t->kind != KIND_REG)
            continue;
        if (((tagSYM *)t->field_28)->field_c_int != cls)
            continue;
        if (((tagSYM *)t->field_24)->kind != 1)
            return 1;
    }
    return 0;
}
