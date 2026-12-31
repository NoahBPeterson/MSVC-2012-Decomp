#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char storage;
};

// 1 when an operand refers to data, not to a function or label.
// @ 0x10170220 forced 0,2,7,8,3,4,5,6,1
int OptIsDataRef(Tuple *t)
{
    if (t->kind == 6)
        return 1;
    if (t->kind == 2 && t->sym->storage != 4 && t->sym->storage != 3 && t->sym->storage != 5 && t->sym->storage != 6)
        return 1;
    return 0;
}
