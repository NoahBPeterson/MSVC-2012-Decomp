// Widen immediates in the tuples of a block.
#include "module.h"
#include "block.h"
#include "fleet/tuple_s012.h"
#include "context.h"



extern Tuple *__fastcall SmdWidenImmediate(Tuple *);

// @ 0x10144c30 exact
void __fastcall SzoWidenImmediates(tagBLOCK *block)
{
    if (tlsContext.module->flags_398_u8 & 0x40)
        return;
    for (Tuple *p = block->first->next; p != block->end; p = p->next)
        SmdWidenImmediate(p);
}
