// Moves the weight of the calls in an inlined function over to the function it went into.
#include "fesymbol.h"
struct tagPOGOCOMP;
struct tagPGOINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGOINFO *info;               // 0x9e
    char field_a2[0x1d];
    int order;                      // 0xbf
    char field_c3[0x3b];
    unsigned char flags;            // 0xfe
};
#pragma pack(pop)
// What the profile says about one function.
struct tagPGOINFO {
    __int64 weight;                 // 0x00
    char field_8[0x10];
    unsigned count;                 // 0x18
    char field_1c[0x1c];
    tagSYMBOL **callees;            // 0x38
    tagPOGOCOMP *component;         // 0x3c
    char field_40[0x28];
    int section;                    // 0x68
};
// A weighted edge between two components.
struct tagCOMPARC {
    tagPOGOCOMP *component[2];      // 0x00
    __int64 weight;                 // 0x08
    tagCOMPARC *next[2];            // 0x10
    tagCOMPARC *prev[2];            // 0x18
};
// A group of functions that are laid out together, or one function of such a group.
struct tagPOGOCOMP {
    union { tagPOGOCOMP *members; tagCALLGRAPHNODE *node; };    // 0x00
    union { tagPOGOCOMP *last; int position; };                 // 0x04
    int size;                       // 0x08
    tagCOMPARC *arcs;               // 0x0c
    tagPOGOCOMP *next;              // 0x10
    union { tagPOGOCOMP *prev; tagPOGOCOMP *group; };           // 0x14
    unsigned short isMember : 1;    // 0x18
    unsigned short isGroup : 1;
    unsigned short field_18_2 : 14;
};
struct Counts { __int64 *first; };
struct tagVCALLS {
    char field_0[0x10];
    unsigned *count;                // 0x10
    Counts *targets;                // 0x14
    Counts *counts;                 // 0x18
};
struct tagPOGODATASET {
    int field_0;
    tagCALLGRAPHNODE *node;         // 0x04
    char field_8[0x14];
    __int64 *counts;                // 0x1c
    char field_20[0x14];
    tagVCALLS *virtualCalls;        // 0x34
};
void PogoLayoutAddArc(tagSYMBOL *, tagSYMBOL *, __int64);
tagSYMBOL *PogoGetVCallSymbol(unsigned);
// @ 0x10212670 forced frame align pad
void PogoLayoutInline(tagSYMBOL *caller, tagSYMBOL *callee, tagPOGODATASET *data, __int64 weight)
{
    tagCALLGRAPHNODE *node = callee->node;
    PogoLayoutAddArc(caller, callee, -weight);
    if (!data)
        return;
    for (int i = 0; (unsigned)i < node->info->count; i++) {
        tagSYMBOL *target = i >= 0 && (unsigned)i < node->info->count ? node->info->callees[i] : 0;
        if (target) {
            __int64 count = i >= 0 && (unsigned)i < data->node->info->count ? data->counts[i] : 0;
            if (count) {
                PogoLayoutAddArc(callee, target, -count);
                PogoLayoutAddArc(caller, target, count);
            }
        }
    }
    tagVCALLS *calls = data->virtualCalls;
    if (calls) {
        for (unsigned i = 0; i < *calls->count; i++) {
            __int64 count = calls->counts->first[i];
            __int64 id = calls->targets->first[i];
            if (id) {
                tagSYMBOL *target = PogoGetVCallSymbol((unsigned)id - 1);
                if (target) {
                    PogoLayoutAddArc(callee, target, -count);
                    PogoLayoutAddArc(caller, target, count);
                }
            }
        }
    }
}
