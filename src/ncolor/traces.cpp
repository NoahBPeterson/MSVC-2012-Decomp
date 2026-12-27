// Traces: sets of blocks that share a register allocation.
#include "fleet/ncolor_internal_s003.h"
#include "pool.h"
#include "context.h"

// @ 0x102221d0 exact
void NColFreeTrace(tagNCOLTRACE *trace)
{
    if (trace->blocks)
        SbvFree(trace->blocks);
    trace->next = ((tagNCOLTRACE * volatile&)tlsContext.freeTraces);
    ((tagNCOLTRACE * volatile&)tlsContext.freeTraces) = trace;
}

// @ 0x10222450 exact
tagNCOLTRACE *NColNewTrace()
{
    tagNCOLTRACE *trace;
    if (!((tagNCOLTRACE * volatile&)tlsContext.freeTraces)) {
        trace = (tagNCOLTRACE *)getmem(8, 4);
    } else {
        trace = ((tagNCOLTRACE * volatile&)tlsContext.freeTraces);
        ((tagNCOLTRACE * volatile&)tlsContext.freeTraces) = trace->next;
    }
    tagBV *bv = BvAllocPbv(MP_8);
    bv->width = 8;
    trace->blocks = bv;
    return trace;
}

// @ 0x102227f0 exact
void NColSetBlockTrace(tagNCOLTRACE *trace, int block)
{
    tagNCOLBLOCKDATA *bd = ((tagNCOLBLOCKDATA *&)tlsContext.blockData) + block;
    tagNCOLTRACE *old = bd->trace;
    tagNCOLTRACE *saved = old;
    tagSBVNEXTPOS pos;
    if (!old) {
        SbvSetBit((tagBV *)trace->blocks, block);
        bd->trace = trace;
        return;
    }
    unsigned b = SbvNextEx((tagBV *)old->blocks, &pos);
    while (b != (unsigned)-1) {
        SbvSetBit((tagBV *)trace->blocks, b);
        tagNCOLBLOCKDATA *target = ((tagNCOLBLOCKDATA *&)tlsContext.blockData) + b;
        target->trace = trace;
        b = SbvNextEx(0, &pos);
    }
    NColFreeTrace(saved);
}
