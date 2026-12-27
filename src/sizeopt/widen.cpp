// Widen immediates in the tuples of a block.
#include "fleet/tuple_s012.h"
#include "context.h"

struct tagMOD {
    char filler[0x398];             // 0..0x397
    unsigned char flags;            // 0x398, bit 6 suppresses widening
};

struct tagBLOCK {
    char filler[0x1c];              // 0..0x1b
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

extern Tuple *__fastcall SmdWidenImmediate(Tuple *);

// @ 0x10144c30 exact
void __fastcall SzoWidenImmediates(tagBLOCK *block)
{
    if (tlsContext.module->flags & 0x40)
        return;
    for (Tuple *p = block->first->next; p != block->end; p = p->next)
        SmdWidenImmediate(p);
}
