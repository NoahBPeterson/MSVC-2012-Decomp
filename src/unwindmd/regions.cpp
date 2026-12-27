// build: /Ob1
#include "unwind.h"
#include "context.h"

struct tagFUNC {
    char field_0[0xbc];
    tagWRAPLST *regions;
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags;
};
void UWCalcLocalLiveRegs(tagFUNC *);
void UWPropagateLiveRegs(tagFUNC *);
void UWGenerateChainedInfoTree(tagFUNC *);
void UWAttachPogoSeparatedCodeChain(tagFUNC *);
void UWHandleEmptyLinks(tagWRAPLST *);
void UWCollapseChains(tagWRAPLST *);
int UWBuildEpilogUnwindCodes(tagFUNC *, tagWRAPRGN *);
void UWBuildEpilogUnwindInfo(tagFUNC *, tagWRAPLST *);

// @ 0x10114df0 exact
int UWShouldEmitEpilogUnwind()
{
    return (tlsContext.module->flags >> 29) & 1;
}

// @ 0x10198610 forced 0,2,3,1
tagWRAPRGN *UWFindWrapParentRegion(tagWRAPRGN *region, long mask)
{
    while ((region->mask | mask) != mask)
        region = region->parent;
    return region;
}

// @ 0x101988a0 exact
void UWSetParent(tagWRAPRGN *region, tagWRAPRGN *parent)
{
    region->parent = parent;
    if (parent) {
        tagWRAPLST *link = (tagWRAPLST *)getmem(0, sizeof(tagWRAPLST));
        link->next = parent->children;
        parent->children = link;
        link->region = region;
    }
}

// @ 0x10190860 exact
void UWHandleShrinkWrapping(tagFUNC *func)
{
    UWCalcLocalLiveRegs(func);
    UWPropagateLiveRegs(func);
    UWGenerateChainedInfoTree(func);
    UWAttachPogoSeparatedCodeChain(func);
    UWHandleEmptyLinks(func->regions);
    UWCollapseChains(func->regions);
}

// @ 0x101a93c0 forced frame align pad
void UWBuildEpilogUnwindInfo(tagFUNC *func, tagWRAPRGN *region)
{
    UWBuildEpilogUnwindCodes(func, region);
    UWBuildEpilogUnwindInfo(func, region->children);
}

// @ 0x10114ea0 forced frame align on
void UWBuildEpilogUnwindInfo(tagFUNC *func, tagWRAPLST *regions)
{
    for (; regions; regions = regions->next)
        UWBuildEpilogUnwindInfo(func, regions->region);
}
