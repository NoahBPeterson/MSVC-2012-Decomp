// Clearing the visited marks of a function's code.
#include "func.h"
#include "block.h"
#include "tuple.h"

struct tagFUNCBODY { char pad_0[0x1c]; Tuple *first; };

// @ 0x1007c500 exact
void LgoClearCodeVisited(tagFUNC *func)
{
    for (Tuple *t = (*func->blocks_block)->first; t; t = t->next)
        *(unsigned char *)&t->field_24 = 0;
}
