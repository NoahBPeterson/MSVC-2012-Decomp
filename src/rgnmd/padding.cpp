// build: ltcg /Ob1
#include "tuple.h"
#include "context.h"

enum RegionTransitionType { RegionOpen, RegionClose };
void RgnMdPadEhCommon(Tuple *, tagREGION *, RegionTransitionType);
extern TupleType g_103fa844;

// The linked setter preserves the new instruction in ecx.
void Tuple::set_region(tagREGION *region)
{
    block = tlsContext.managed ? 0 : (tagBLOCK *)region;
}

// @ 0x101b2d00 exact
void RgnMdPadEhOpen(Tuple *t, tagREGION *region)
{
    RgnMdPadEhCommon(t, region, RegionOpen);
}

// @ 0x101b2d10 exact
void RgnMdPadEhClose(Tuple *t, tagREGION *region)
{
    RgnMdPadEhCommon(t, region, RegionClose);
}

// @ 0x1004d6c0 exact
Tuple *RgnMdInsertNopAfter(Tuple *where, int state, tagREGION *region)
{
    Tuple *nop = Tuple::MakeInstr(0x16b, g_103fa844, Tuple::InsertAfter, where);
    nop->line = 0;
    nop->field_2c = state;
    nop->set_region(region);
    return nop;
}

// @ 0x10118d70 forced 0,1,3,2; frame align pad
void RgnMdPadStateChange(Tuple *t)
{
    Tuple *prev = Tuple::FindPrevLoweredInstr(t);
    if (prev && prev->opcode == 0x18)
        RgnMdInsertNopAfter(prev, prev->field_2c, (tagREGION *)prev->block);
}
