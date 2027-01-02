// build: ltcg
// Exception-handler flow simulation. This file is built with the
// whole-program link so the linker knows FgTakenNotTaken (defined
// below, as in fg/queries.cpp, on the fg arc/block layout: outgoing
// arc at block+0xc, nextOut at arc+0, destination at arc+0xc) leaves
// the block pointer in ecx across the call, as in the original build.
#include "fleet/pogofg_s048.h"
#include "context.h"

__declspec(noinline) void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = *(tagARC **)((char *)block + 0xc);
    tagARC *second = *(tagARC **)first;
    *taken = first;
    tagBLOCK *destination = *(tagBLOCK **)((char *)second + 0xc);
    *notTaken = second;
    if (destination != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

// @ 0x1020e990 exact
void __fastcall PogoFgSimulateEHFlow(tagFUNC *func)
{
    if (tlsContext.tls_dc54)
        return;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (*(void **)&b->outgoing && **(void ***)&b->outgoing) {
            if (b->last->prev->opcode == 0x54d) {
                tagARC *taken, *notTaken;
                FgTakenNotTaken(b, &taken, &notTaken);
                *(int *)&taken->field_10 |= 0x40;
            }
        }
    }
}
