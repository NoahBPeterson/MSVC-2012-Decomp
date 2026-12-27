// build: ltcg
// Split a hot-zone boundary and redirect branches that cross it.
#include "context.h"
struct tagFUNC;
struct tagSYMBOL;
struct tagHOTZONE;
struct tagBLOCK;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;

class Tuple {
public:
    char pad_00[4];
    Tuple *next;
    char pad_08[4];
    unsigned char kind;
    char pad_0d[0xb];
    Tuple *prev;
    char pad_1c[8];
    tagSYMBOL *symbol;
    char pad_28[4];
    tagSYMBOL *label;
    Tuple *src;
    char pad_34[8];
    Tuple *defaultLabel;
    Tuple *cases;

    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char pad_10[8];
    unsigned __int64 count;
    unsigned char countValid;
};

struct LoopInfo {
    char pad_00[8];
    LoopInfo *parent;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char pad_10[0xc];
    Tuple *marker;
    char pad_20[0x8c];
    LoopInfo *loop;
    char pad_b0[4];
    tagHOTZONE *zone;
    char pad_b8[4];
    unsigned char countValid;
    char pad_bd[1];
    short depth;
    char pad_c0[0x10];
    unsigned __int64 count;
};

struct ZoneExit {
    tagBLOCK *block;
    ZoneExit *next;
};

struct tagHOTZONE {
    tagHOTZONE *parent;
    tagHOTZONE *child;
    tagHOTZONE *next;
    tagBLOCK *first;
    tagBLOCK *last;
    ZoneExit *exits;
    char pad_18[8];
    int field_20;
};

tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);

// Keep these predicates visible to LTCG, which can then keep the zone in ecx.
__declspec(noinline) int NColHotZoneIsParent(tagHOTZONE *zone, tagHOTZONE *other)
{
    for (; other; other = other->parent)
        if (zone == other)
            return 1;
    return 0;
}

__declspec(noinline) int NColZoneIsProblematic(tagHOTZONE *zone)
{
    if (zone->field_20 || !zone->exits)
        return 1;
    tagBLOCK *target = zone->last->next;
    for (ZoneExit *e = zone->exits; e; e = e->next)
        for (tagARC *a = e->block->outgoing; a; a = a->nextOut)
            if (a->destination != target && !NColHotZoneIsParent(zone, a->destination->zone))
                return 1;
    return 0;
}

static __forceinline Tuple *LabelPad(tagBLOCK *pad, tagBLOCK *boundary)
{
    pad->loop = boundary->loop ? boundary->loop->parent : 0;
    pad->depth = boundary->depth > 0 ? boundary->depth - 1 : 0;
    pad->zone = boundary->zone ? boundary->zone->parent : 0;
    return FgMakeLabelInBlock(newlabel(), pad);
}

// A separate value-returning test keeps the AND on the shifted kind.
static __forceinline unsigned BranchMask(unsigned char kind)
{
    unsigned mask = (1u << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void Redirect(tagBLOCK *from, tagSYMBOL *oldLabel, Tuple *label)
{
    Tuple *branch = from->next->marker->prev;
    if (!BranchMask(branch->kind))
        return;
    if (branch->kind == 0x11) {
        if (branch->src->symbol == oldLabel)
            Tuple::ReplaceBranchTarget(branch, label, 1);
    } else {
        if (branch->defaultLabel && branch->defaultLabel->label == oldLabel)
            Tuple::ReplaceBranchTarget(branch, label, 0);
        for (Tuple *c = branch->cases; c; c = c->next)
            if (c->prev->label == oldLabel)
                Tuple::ReplaceBranchTarget(c, label, 0);
    }
}

// @ 0x101a4190 forced 0,1,2,3,4,5,46,47,6,7,9,10,12,13,15,16,18,19,20,21,22,23,24,25,35,36,37,45,8,11,14,17/26,27,28,29,30,31,32,33,34,38,39,40,41,42,43,44; reg head edx
int NColForceLandingPadsAux(tagHOTZONE *zone, tagFUNC *func)
{
    if (!zone || NColZoneIsProblematic(zone))
        return 0;
    tagBLOCK *first = zone->first;
    tagBLOCK *before = first->prev;
    tagARC *a;
    for (a = before->outgoing; a; a = a->nextOut)
        if (!NColHotZoneIsParent(zone, a->destination->zone))
            break;
    if (!a)
        return 0;

    tagBLOCK *pad = FgSplitBlock(func, before, first->marker);
    Tuple *label = LabelPad(pad, first);
    Tuple *head = first->marker->next;
    tagSYMBOL *oldLabel = head->kind == 0x1a ? head->label : 0;
    tagARC *next;
    for (a = first->incoming; a; a = next) {
        next = a->nextIn;
        tagBLOCK *from = a->source;
        if (!NColHotZoneIsParent(zone, from->zone)) {
            FgChangeSink(a, pad, func);
            if (oldLabel)
                Redirect(from, oldLabel, label);
        }
    }
    FgAddArc(func, pad, first);
    if (tlsContext.profileMode == 2) {
        pad->count = 0;
        pad->countValid = 1;
        for (a = pad->incoming; a; a = a->nextIn) {
            if (!a->countValid) {
                pad->countValid = 0;
                break;
            }
            pad->count += a->count;
        }
        pad->outgoing->countValid = pad->countValid;
        pad->outgoing->count = pad->count;
    }
    return 1;
}

// @ 0x101a2a10 forced 0,1,2,3,4,5,34,35,6,7,9,10,12,13,15,30,16,17,18,19,29,31,33,20,21,22,23,24,25,27,28,8,11,14/26,32; frame align pad
int NColForceSinkPadsAux(tagHOTZONE *zone, tagFUNC *func)
{
    if (!zone || NColZoneIsProblematic(zone))
        return 0;
    tagBLOCK *last = zone->last;
    tagBLOCK *sink = last->next;
    tagARC *a;
    for (a = sink->incoming; a; a = a->nextIn)
        if (!NColHotZoneIsParent(zone, a->source->zone))
            break;
    if (!a)
        return 0;

    tagBLOCK *pad = FgSplitBlock(func, last, sink->marker);
    Tuple *label = LabelPad(pad, last);
    tagSYMBOL *oldLabel = sink->marker->next->label;
    for (ZoneExit *e = zone->exits; e; e = e->next) {
        tagBLOCK *from = e->block;
        tagARC *arc = (tagARC *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)sink);
        FgChangeSink(arc, pad, func);
        Redirect(from, oldLabel, label);
    }
    tagARC *out = FgAddArc(func, pad, sink);
    if (tlsContext.profileMode == 2) {
        out->countValid = pad->countValid;
        out->count = pad->count;
    }
    return 1;
}

// Keep the recursive driver from forcesinks.cpp last. In the standalone LTCG
// link this gives both auxiliaries a named boundary before their cold pieces.
// A caller here also avoids treating a nearby callee as a jump into a cold block.
int NColForceSinkAndLandingPads(tagHOTZONE *zone, tagFUNC *func)
{
    int changed = 0;
    for (; zone; zone = zone->next) {
        changed |= NColForceSinkAndLandingPads(zone->child, func);
        changed |= NColForceSinkPadsAux(zone, func);
        changed |= NColForceLandingPadsAux(zone, func);
    }
    return changed;
}
