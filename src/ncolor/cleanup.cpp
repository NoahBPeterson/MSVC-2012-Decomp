// Cleanup of a load candidate.
#include "ncolload.h"
#include "tuple.h"
#include "context.h"

void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);

// @ 0x100c64b0 forced 0,2/1; frame align pad
void NColCleanupLoad(tagNCOLLOAD *load)
{
    unsigned kind = load->flags & 0xf;
    if (kind == 4) {
        unsigned reg = load->position;
        NColRemoveDummyComponentUses(tlsContext.tuples[reg], load->def, reg);
    }
}
