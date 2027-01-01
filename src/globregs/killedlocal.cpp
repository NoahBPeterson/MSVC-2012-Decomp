// Collect the locals killed on entry to a function, for the global-register pass.
#include "func.h"

struct KillSym {
    char pad_0[0x44];
    unsigned char byte_44;
};
struct KillTuple {
    void *vtable;                                   // 0x0
    KillTuple *next;                                // 0x4
    int opcode;                                     // 0x8
    char pad_c[0x18];
    KillSym *sym;                                   // 0x24
    char pad_28[0xc];
    KillTuple *dst;                                 // 0x34
    char pad_38[4];
    unsigned char flags3;                           // 0x3c
};
struct KillBlock {
    char pad_0[0x1c];
    KillTuple *first;                               // 0x1c
};
struct KillBlockList {
    KillBlock *head;
};
// @ 0x1016b6c0 forced 0,7,1,6,2,5,3,4
void GrgCollectEnterKilledLocal(tagFUNC *func)
{
    if (!(func->flags_e4 & 0x80000000))
        return;
    for (KillTuple *t = ((KillBlockList *)func->blocks)->head->first; t; t = t->next) {
        if (t->opcode == 0x577 && (t->flags3 & 1))
            t->dst->sym->byte_44 |= 1;
    }
}
