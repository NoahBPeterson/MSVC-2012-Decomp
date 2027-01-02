#include "regions.h"
#include "context.h"
void RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void RgnRethreadRegions(tagFUNC *, int);
void RgnMdPrepFunclet(tagREGION *, tagFUNC *);
void RgnMdCloseFunclet(Tuple *, tagREGION *);
void RgnMdLowerRemainingEH(tagFUNC *, tagFUNC *);
void PogoLowerProbes(tagFUNC *);
void PogoRecordDynInstr(tagFUNC *);
void PogoMdLEAFixup(tagFUNC *);

// @ 0x10106170 forced 0,1,2,3,18,20,4,5,6,7,16,17,9,10,19,11,8/12,13,14,15; speed off
void RgnMdOpenFunclet(Tuple *t, tagREGION *region)
{
    if (region->kind != 8 && region->kind != 6 && region->kind != 5 && region->kind != 7)
        return;
    region->start = t;
    tagREGION *outer;
    if (region->kind == 3 || region->kind == 2 || region->kind == 7)
        outer = region->parent;
    else
        outer = region->parent->parent;
    for (;;) {
        if (!outer)
            return;
        if (outer->kind != 2) {
            if (outer->kind == 8)
                break;
            if (outer->kind != 3) {
                if (outer->kind == 5 || outer->kind == 6 || outer->kind == 7)
                    break;
                outer = outer->parent;
            }
        }
        outer = outer->parent;
    }
    region->flags |= 2;
    outer->flags |= 1;
}

// @ 0x101040f0 forced 0,4,1,2,3,5,7,9,16,10,14,15,11,12,13,17,8/6; conv ?RgnMdPrepFunclet@@YIXPAUtagREGION@@PAUtagFUNC@@@Z dead=1; shrinkwrap off
void RgnMdFindFunclets(tagFUNC *func)
{
    RgnPropagateRegionsThruFlowGraph(func);
    RgnRethreadRegions(func, 1);
    tlsContext.tls_119e8 = 0;
    for (RegionList *p = (RegionList *)func->regions; p; p = p->next)
        if (p->region->kind == 7)
            RgnMdPrepFunclet(p->region, func);
    if (tlsContext.profileMode == 1)
        PogoLowerProbes(func);
    if (tlsContext.profileMode == 2)
        PogoRecordDynInstr(func);
    RgnWalkRegionBoundaries(func, RgnMdOpenFunclet, RgnMdCloseFunclet, 0, 0, 0);
    RgnMdLowerRemainingEH(func, func);
    for (RegionList *p = (RegionList *)func->regions; p; p = p->next) {
        tagREGION *r = p->region;
        if (r->kind == 7 || r->kind == 8 || r->kind == 6 || r->kind == 5)
            RgnMdLowerRemainingEH(r->funclet, func);
    }
    PogoMdLEAFixup(func);
}
