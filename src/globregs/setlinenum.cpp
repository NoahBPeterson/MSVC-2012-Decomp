// Remembering the source line of the instruction being allocated, in the global-register pass.
#include "func.h"
#include "tuple.h"
#include "context.h"


// @ 0x1016be40 forced 0,1,3,9,10,11,2,4,5,6,7,8
void __fastcall GrgSetLineNum(Tuple *t, tagFUNC *func)
{
    Tuple *p = t;
    while (p && p->line == 0)
        p = p->prev;
    if (!p) {
        p = t;
        while (p && p->line == 0)
            p = p->prev;
        if (!p) {
            p = t;
            p->line = 0;
        }
    }
    tlsContext.line = p->line;
    if (p->line)
        tlsContext.sourceLine = p->line + func->line_base;
}
