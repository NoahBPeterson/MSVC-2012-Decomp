#include "flowblocks.h"
#include "context.h"

struct tagSYM {
    char field_0[0x34];
    tagSYM *nextMember, *nextGroup;
    Tuple *uses;
};

// @ 0x10141440 forced 0,1,2,3,4,5,6,10,9,11,7,8~
tagSYM *AddToGroups(tagSYM *groups, tagSYM *sym, Tuple *use)
{
    tagSYM *group = groups;
    for (; group; group = group->nextGroup) {
        tagSYM *member = group;
        while (member && member != sym)
            member = member->nextMember;
        if (member)
            break;
    }
    if (!group) {
        sym->nextMember = 0;
        sym->nextGroup = groups;
        use->ud_link = 0;
        groups = sym;
        sym->uses = use;
    } else {
        use->ud_link = group->uses;
        do {
            group->uses = use;
            group = group->nextMember;
        } while (group);
    }
    return groups;
}

void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// @ 0x10085ad0 forced 0,1,3,4,2,5,6,7,8,9; speed off; counts entry=1000 bi@1.0=0:0:0 fill
void MscFixOpexitGoto(tagFUNC *func)
{
    tagFLOWGRAPH *graph = func->graph;
    Tuple *t = graph->last->last;
    while (t && t->kind != 0x1a)
        t = t->prev;
    // The copy keeps the test below apart from the loop's, as in the original.
    Tuple *exit = t;
    if (!exit)
        return;
    tagBLOCK *sink = (tagBLOCK *)exit->field_28;
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        Tuple *branch = b->last->prev;
        if (branch->opcode == 0x54e) {
            Tuple::ReplaceBranchTarget(branch, exit, 0);
            FgChangeSink(b->outgoing, sink, func);
        }
    }
}

struct RegionLink {
    tagREGION *region;
    RegionLink *next;
};
struct tagREGION {
    int field_0, kind, field_8;
    RegionLink *children;
};
Tuple *RgnNextTupInRgn(Tuple *, tagREGION *);

// @ 0x100c71b0 forced 0,3,4,9,11,12,1,2,5,8,6,7,10; speed off; reg t193 ecx
tagREGION *MscGetNearestEnclosingTryRegion(Tuple *target, tagREGION *region)
{
    for (RegionLink *p = region->children; p; p = p->next) {
        tagREGION *found = MscGetNearestEnclosingTryRegion(target, p->region);
        if (found)
            return found;
    }
    if (region->kind == 3) {
        Tuple *t = tlsContext.func->graph->first->marker;
        while ((t = RgnNextTupInRgn(t, region)) != 0)
            if (target == t)
                return region;
    }
    return 0;
}
