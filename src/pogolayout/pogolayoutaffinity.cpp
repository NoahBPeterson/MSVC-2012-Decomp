// build: /GS
// Which of the four ways to join two components puts related functions closest together.
#include "fesymbol.h"
#include <string.h>
#pragma intrinsic(memset)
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
enum PPAFF { PPAFF_0, PPAFF_1, PPAFF_2, PPAFF_3 };
void PogoLayoutComputeAffinity(tagPOGOCOMP *, tagPOGOCOMP *, __int64 * const, int);
// @ 0x10212180 forced frame align pad
PPAFF PogoLayoutAffinity(tagPOGOCOMP *a, tagPOGOCOMP *b)
{
    int best = 0;
    __int64 scores[4];
    tagPOGOCOMP group;
    memset(scores, 0, sizeof(scores));
    group.members = 0;
    group.group = 0;
    group.next = 0;
    group.size = 0;
    group.last = 0;
    group.isGroup = 0;
    if (!b->isGroup) {
        group.isGroup = 1;
        group.last = b;
        group.members = b;
        b->position = 1;
        b->group = &group;
        group.size = 1;
        b = &group;
    }
    PogoLayoutComputeAffinity(a, b, scores, 0);
    PogoLayoutComputeAffinity(b, a, scores, 1);
    if (group.isGroup)
        group.members->group = 0;
    for (int i = 1; i < 4; i++)
        if (scores[i] > scores[best])
            best = i;
    return (PPAFF)best;
}
