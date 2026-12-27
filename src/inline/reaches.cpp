// Whether an inline assembly region reaches the exit.
#include "fleet/tuple_s012.h"
#include "context.h"

#pragma pack(push, 1)
struct AsmLabel {
    char field_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

// @ 0x101c9aa0 forced 0,1,4,6,7,8,10,11,12,13,9,5,2,3; counts entry=1000 bi@1.0=0:0:0 fill; speed off; shrinkwrap off
int __fastcall AsmReachesExit(Tuple *start)
{
    for (Tuple *t = start->next; ; t = t->next) {
        if (t->kind == 0x18)
            return 1;
        if (t == start)
            return 0;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x547) {
            AsmLabel *label = (AsmLabel *)t->src->field_24;
            t = label->target;
            continue;
        }
        if (t->kind != 0x14 || t->opcode != 0x58f || tlsContext.profileMode != 2)
            return 0;
    }
}
