// Indirect-store test in lowerw.obj.
#include "symbol.h"
extern unsigned char __fastcall WvmSymRequiresIndir(tagSYM *sym);

// @ 0x100ebbb0 forced 0,1,2,4,6,7,8,5,3
int __fastcall WvmLoIsIndirectStore(Tuple *t)
{
    tagSYM *p = (tagSYM *)t->field_34_i32;
    if (!p)
        return 0;
    if (t->opcode == 0x525 && (t->type.bits & 0x1f000) != 0x7000)
        return 0;
    unsigned char k = p->kind_c;
    if (k == 6)
        return 1;
    if (k != 2)
        return 0;
    return (unsigned char)WvmSymRequiresIndir((tagSYM *)p->field_24_p);
}
