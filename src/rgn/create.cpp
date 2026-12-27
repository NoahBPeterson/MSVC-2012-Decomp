#include "handlers.h"
#include "context.h"

char *getmem(unsigned, unsigned);
void RgnPushRegionChild(tagREGION *, tagREGION *);

// @ 0x10097120 forced 0,2,1
tagREGION *RgnMakeRegion(REGIONKIND kind, Tuple *start, int id, tagREGION *parent)
{
    tagREGIONLIST *link = (tagREGIONLIST *)getmem(0, sizeof(tagREGIONLIST));
    tagREGION *region = (tagREGION *)getmem(0, sizeof(tagREGION));
    link->next = tlsContext.function->regions;
    link->region = region;
    tlsContext.function->regions = link;
    region->children = 0;
    region->attributes &= ~1u;
    region->kind = kind;
    region->start = start;
    region->id = id;
    region->parent = parent;
    if (parent)
        RgnPushRegionChild(parent, region);
    return region;
}

// @ 0x101b42d0 forced frame align pad
void RgnCreateAndPushFilter(int id, Tuple *start)
{
    tlsContext.region->flags |= 2;
    tlsContext.region = RgnMakeRegion(RK_FILTER, start, id, tlsContext.region);
    tlsContext.region->info = (HandlerInfo *)start->inlineList;
}

// @ 0x101b4310 forced frame align pad
void RgnCreateAndPushExcept(int id, Tuple *start)
{
    tlsContext.region->flags |= 1;
    tlsContext.region = RgnMakeRegion(RK_EXCEPT, start, id, tlsContext.region);
    tlsContext.region->info = (HandlerInfo *)start->inlineList;
}
