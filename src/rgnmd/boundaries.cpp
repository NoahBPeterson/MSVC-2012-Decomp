#include "regions.h"
#include "context.h"
char *getmem(unsigned, unsigned);
tagFUNCLOC *UWGetFuncLoc(Tuple *);
void RgnMdOpenSehRegion(Tuple *, tagREGION *);

// @ 0x101b4030 forced 0,5,1,2,4/3; ftail L11 off; speed off
void RgnMdCloseSehRegion(Tuple *t, tagREGION *region)
{
    if (region->kind != 3)
        return;
    Boundary *entry = (Boundary *)getmem(0, sizeof(Boundary));
    entry->first = UWGetFuncLoc(region->start);
    entry->last = UWGetFuncLoc(Tuple::FindPrevInstr(t));
    entry->region = region;
    entry->next = 0;
    if (!tlsContext.tls_119e0)
        tlsContext.tls_119e0 = tlsContext.tls_119e4 = entry;
    else {
        tlsContext.tls_119e4->next = entry;
        tlsContext.tls_119e4 = entry;
    }
    region->start = 0;
}

// @ 0x101b3d40 forced 0,4,1,3,5,2
void RgnMdFindSEHBoundaries(tagFUNC *func)
{
    for (RegionList *p = (RegionList *)func->regions; p; p = p->next)
        if (p->region->kind == 4)
            p->region->location = 0;
    tlsContext.tls_119e0 = tlsContext.tls_119e4 = 0;
    RgnWalkRegionBoundaries(func, RgnMdOpenSehRegion, RgnMdCloseSehRegion, 1, (func->flags >> 19) & 1, 1);
    *(Boundary **)&func->field_34 = tlsContext.tls_119e0;
}
