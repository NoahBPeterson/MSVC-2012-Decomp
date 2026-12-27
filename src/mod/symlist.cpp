// Lists of symbols that are still to be written out.
#include "mod.h"
#include "context.h"

// Call `visit` for every symbol on the module's list of symbols to emit.
// @ 0x101d79e0 exact
void ModWalkToBeEmittedSyms(void (__fastcall *visit)(tagSYMBOL *))
{
    tagSYMLIST *p = tlsContext.module->toBeEmitted;
    for (; p; p = p->next) {
        if (p->symbol)
            visit(p->symbol);
    }
}
