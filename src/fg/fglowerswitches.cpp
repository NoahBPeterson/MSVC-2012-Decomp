// Lowers every switch jump table of the function, setting the current line for each.
#include "arc.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
void __fastcall SwMdLowerJumpTable(Tuple *t, tagFUNC *func);
// @ 0x1011b380 forced 0,1,5,6,2,3,4; frame align pad
void __fastcall FgLowerSwitches(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x550) {
            ((unsigned &)tlsContext.line) = t->line;
            if (t->line)
                ((unsigned &)tlsContext.sourceLine) = t->line + func->firstLine_u;
            next = t->prev;
            SwMdLowerJumpTable(t, func);
        }
    }
}
