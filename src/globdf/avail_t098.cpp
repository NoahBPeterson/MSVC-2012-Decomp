// Global data-flow: compute the gen/kill sets of a block for available expressions.
#include "globopt.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void __fastcall GdfZeroGenKillForAvail();
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);

struct BlockExt {
    char pad_0[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
};
struct Head { char pad_0[4]; Tuple *first; };

// Superseded by src/globdf/avail_genkill.cpp (open 97%).
void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block)
{
    BlockExt *b = (BlockExt *)block;
    void *a = b->field_44;
    void *c = b->field_48;
    void *d = b->field_4c;
    _ReadWriteBarrier(); // Fetch all three block fields before assigning TLS.
    ((void *&)tlsContext.availableAtEnd) = a;
    ((void *&)tlsContext.tls_dd68) = c;
    ((void *&)tlsContext.killedInBlock) = d;
    GdfZeroGenKillForAvail();
    for (Tuple *t = ((Head *)block->field_1c)->first; t != block->first; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            GdfUpdateGenKillForAvail(t);
    }
    tlsContext.availableAtEnd = 0;
    tlsContext.tls_dd68 = 0;
    tlsContext.killedInBlock = 0;
}
