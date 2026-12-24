// build: ltcg
// @ 0x101050b0 forced 0,16,2,3,4,5,6,7,8,10,11,12,33,17,24,25,18,19,20,22,23,14,15,32,29,30,13~,31,9,26,27,37,28,38,40,41,42,44,39,21~,1/34,35,36,43; counts entry=1000 bi@37.0=0:0:0 bi@89.0=0:0:0 bi@97.0=0:0:0 fill; speed off
// RgnWalkRegionBoundaries: walk a function's tuple list, reporting region boundaries to two callbacks.
#include "tuple.h"

struct tagREGION {
    int id, kind;
    Tuple *start;
    int field_c;
    tagREGION *parent;
    char field_14[0x48];
    Tuple *first, *last;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;      // 0x1c
    Tuple *last;       // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *entry;   // 0
    tagBLOCK *exit;    // 4
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;   // 8
    char field_c[0x20];
    tagREGION *field_2c;   // 0x2c
};

void RgnWalkRegionPath(Tuple *t, tagREGION *from, tagREGION *to, void (*visit)(Tuple *, tagREGION *));

// The next region outwards that counts: the body regions (kinds 2, 3 and 7) belong to the region around them.
static __forceinline tagREGION *GetOuterRegion(tagREGION *region)
{
    if (region->kind == 2 || region->kind == 3 || region->kind == 7)
        return region->parent;
    return region->parent->parent;
}

// Has its body here because RgnWalkRegionBoundaries relies on it leaving edx alone.
__declspec(noinline) int RgnIs1ContainedBy2(tagREGION *inner, tagREGION *outer)
{
    if (!inner || !outer)
        return 0;
    while (inner) {
        if (inner == outer || GetOuterRegion(inner) == outer)
            return 1;
        inner = GetOuterRegion(inner);
    }
    return 0;
}

void __fastcall RgnWalkRegionBoundaries(tagFUNC *func, void (*enter)(Tuple *, tagREGION *),
                                        void (*leave)(Tuple *, tagREGION *),
                                        int skipNoRegion, int startAtRoot, int skipLabels)
{
    tagREGION *region = startAtRoot ? func->field_2c : 0;
    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR) && (skipLabels || t->kind != 0x1a) && t->opcode != 0x59f)
            continue;
        if (t->region == region)
            continue;
        if (skipNoRegion && !t->region)
            continue;
        while (region && !RgnIs1ContainedBy2(Tuple::GetRegion(t), region)) {
            if (leave)
                leave(t, region);
            // GetOuterRegion, but the original tests kind 3 first here
            if (region->kind == 3 || region->kind == 2 || region->kind == 7)
                region = region->parent;
            else
                region = region->parent->parent;
        }
        RgnWalkRegionPath(t, Tuple::GetRegion(t), region, enter);
        region = Tuple::GetRegion(t);
    }
    if (leave) {
        Tuple *t = func->graph->exit->last;
        while (t && t->kind != 0x18)
            t = t->prev;
        while (region && !(startAtRoot && func->field_2c == region)) {
            leave(t, region);
            region = GetOuterRegion(region);
        }
    }
}
