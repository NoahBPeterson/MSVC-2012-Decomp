// PogoInlineDecisions: size limit for a function's inline budget, then run the inline decisions for it.
#include "fleet/pogoinline_s056.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;

// The shared header declares the size argument as unsigned int; the public name takes unsigned long.
extern tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *node, unsigned long n);
extern void __fastcall PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *node);

// tagPGD in the shared header puts its +0x5c member at +0x60; this is the member at +0x5c.
struct PgdTail {
    char pad0[0x5c];
    unsigned count;
};

// @ 0x1020fc40 open 90% frame: original pushes ebx/edi in the prologue and has a 0x14 frame; ours shrink-wraps them after the flag tests (frame 0x10). Body otherwise identical.
void __fastcall PogoInlineDecisions(tagCALLGRAPHNODE *node)
{
    if (!(node->flags & 0x10000) && (node->flags & 0x2000)) {
        tagPGD *pgd;
        int limit;
        if (PogoInlineThreshold == 0x32) {
            pgd = node->pgd;
            limit = (int)((double)((PgdTail *)pgd)->count * 11.0);
            if (limit < 100)
                limit = 100;
        } else {
            float ratio = (int)PogoInlineThreshold / 50.0;
            int floorLimit = (int)(ratio * 100.0);
            pgd = node->pgd;
            limit = (int)((int)PogoInlineThreshold / 5.0 * (double)((PgdTail *)pgd)->count);
            if (floorLimit > limit)
                limit = floorLimit;
        }
        if (((PgdTail *)pgd)->count < 0x2328 && limit > 0x2328)
            limit = 0x2328;
        if (limit > 0x61a8)
            limit = 0x61a8;

        if (pgd->num_callsites == 0) {
            node->pgd->num_callsites = (int)PogoPrepAllocateDataSet(node, (unsigned long)-1);
            ((tagPOGODATASET *)node->pgd->num_callsites)->field_8 = *(unsigned *)((char *)node + 0xc7);
        }
        PogoPrepComputeStaticLiveInstCG(node);
        tagPOGODATASET *ds = (tagPOGODATASET *)node->pgd->num_callsites;
        PogoInlineDecisionsFunc(node, node, ds, ds, limit, 0, 0);
    }
}
