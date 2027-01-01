#include "fesymbol.h"
long allotemp(long size, long align);
void RtcReallocateLocal(tagSYMBOL *sym);

// Puts a local whose address is taken between two guard words.
// @ 0x10047df0 exact
void RtcAllocateAddrTaken(tagSYMBOL *sym)
{
    allotemp(4, 0);
    sym->flags_20 |= 0x800;
    sym->offset = allotemp(sym->size, 1 << sym->alignLog2_40);
    allotemp(4, 0);
    RtcReallocateLocal(sym);
}
