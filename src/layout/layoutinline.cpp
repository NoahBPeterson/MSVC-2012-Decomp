// Moves the call counts of an inlined callee from the callee's edges to its caller's.
#include "fesymbol.h"
struct tagMOD;
struct tagLOGNODE;
struct initil {
    int kind;
    initil *next;
    unsigned long key;
};
struct tagPOGOCOUNTS {
    __int64 entry;
    char field_8[0x10];
    unsigned count;                 // 0x18
    char field_1c[0x1c];
    struct tagSYMBOL **callees;     // 0x38
};
#pragma pack(push, 1)
struct tagFUNCINFO {
    char field_0[0x18];
    tagFUNCINFO *nextInLayout;      // 0x18
    char field_1c[0x9e - 0x1c];
    tagPOGOCOUNTS *counts;          // 0x9e
    char field_a2[0xfc - 0xa2];
    unsigned flags;                 // 0xfc
};
#pragma pack(pop)
struct tagLOGEDGE {
    tagLOGEDGE *next;
    int field_4;
    tagLOGNODE *from;               // 0x08
    tagLOGNODE *to;                 // 0x0c
    __int64 weight;                 // 0x10
};
struct tagLOGNODE {
    tagLOGNODE *next;
    int field_4;
    int field_8;
    tagLOGEDGE *edges;              // 0x0c
    int field_10[3];
    tagSYMBOL *sym;                 // 0x1c
    tagLOGNODE *nextInSegment;      // 0x20
    tagLOGNODE *segment;            // 0x24
    tagLOGNODE *lastInSegment;      // 0x28
    int field_2c;
    __int64 weight;                 // 0x30
    int size;                       // 0x38
    int offset;                     // 0x3c
};
struct tagLOGGRAPH {
    tagLOGNODE *nodes;
    int field_4[9];
    unsigned edgeCount;             // 0x28
    int field_2c[2];
    tagLOGNODE *first;              // 0x34
    unsigned nodeCount;             // 0x38
};
struct tagVCALLCOUNTS {
    int field_0[4];
    unsigned *count;                // 0x10
    __int64 **ids;                  // 0x14
    __int64 **counts;               // 0x18
};
struct tagPOGODATASET {
    int field_0;
    tagFUNCINFO *info;              // 0x04
    int field_8[5];
    __int64 *counts;                // 0x1c
    int field_20[5];
    tagVCALLCOUNTS *vcalls;         // 0x34
};
void LayoutAddEdge(tagSYMBOL *from, tagSYMBOL *to, __int64 weight, int unused);
tagSYMBOL *PogoGetVCallSymbol(unsigned id);
static __forceinline tagSYMBOL *Callee(tagFUNCINFO *info, int i)
{
    return i >= 0 && i < info->counts->count ? info->counts->callees[i] : 0;
}
static __forceinline __int64 CallCount(tagPOGODATASET *data, int i)
{
    return i >= 0 && i < data->info->counts->count ? data->counts[i] : 0;
}
// @ 0x10212f40 forced conv ?LayoutAddEdge@@YIXPAUtagSYMBOL@@0_JH@Z dead=3; frame align pad
void LayoutInline(tagSYMBOL *caller, tagSYMBOL *callee, tagPOGODATASET *data, __int64 weight)
{
    tagFUNCINFO *info = callee->info;
    info->flags |= 0x80000;
    LayoutAddEdge(caller, callee, -weight, 0);
    if (data) {
        for (int i = 0; i < info->counts->count; i++) {
            tagSYMBOL *target = Callee(info, i);
            if (target) {
                __int64 count = CallCount(data, i);
                if (count) {
                    LayoutAddEdge(callee, target, -count, 0);
                    LayoutAddEdge(caller, target, count, 0);
                }
            }
        }
        tagVCALLCOUNTS *vcalls = data->vcalls;
        if (vcalls) {
            for (unsigned i = 0; i < *vcalls->count; i++) {
                __int64 count = (*vcalls->counts)[i];
                __int64 id = (*vcalls->ids)[i];
                if (id) {
                    tagSYMBOL *target = PogoGetVCallSymbol((unsigned)id - 1);
                    if (target) {
                        LayoutAddEdge(callee, target, -count, 0);
                        LayoutAddEdge(caller, target, count, 0);
                    }
                }
            }
        }
    }
}
