#include "tuple.h"

// 1 for a return right behind the function's entry.
// @ 0x101967d0 forced 0,1,7,8,2,3,4,5,6
int CoIsLoneRet(Tuple *t)
{
    t = t->prev;
    if (!t || t->opcode != 0x597)
        return 0;
    t = t->prev;
    if (!t || t->opcode != 0x595)
        return 0;
    t = t->prev;
    if (!t || t->kind != 0x17)
        return 0;
    return 1;
}
