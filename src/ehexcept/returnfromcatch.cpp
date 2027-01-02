#include "tuple.h"
#pragma pack(push, 1)
struct Label {
    char field_0[0x37];
    Tuple *tuple;
};
#pragma pack(pop)

// 1 for an instruction that leaves a catch block: the special return, or a jump to a block that begins with an exit.
// @ 0x10101ec0 forced 0,1,2,3,4,5,7,6,8,9
int TupIsReturnFromCatch(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->opcode == 0x528)
        return 1;
    if (t->opcode != 0x547)
        return 0;
    Tuple *target = ((Label *)t->src->sym)->tuple->next;
    while (target->kind == 0x1a)
        target = target->next;
    return target->kind == 0x18;
}
