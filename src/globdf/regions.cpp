// globdf.obj: resetting region constants after data-flow analysis.
#include "func.h"

struct GdfRegion {
    char pad_0[4];
    GdfRegion *next;              // 4
    char pad_8[5];                // 8..0xc
    unsigned char flags;          // 0xd
    char pad_e[0xe];              // 0xe..0x1b
    void *field_1c;               // 0x1c
    char pad_20[0x10];            // 0x20..0x2f
    void *field_30;               // 0x30
    void *field_34;               // 0x34
};

struct GdfConstNode {
    void *field_0;                // 0
    GdfConstNode *next;           // 4
    char pad_8[0x14];             // 8..0x1b
    unsigned int field_1c;        // 0x1c
};

struct GdfFuncNode {
    void *field_0;                // 0
};

// @ 0x1017b360 forced 0,1,2,3,4,5,6,8,9,10,7
void GdfResetRegionConstants(tagFUNC *func)
{
    GdfRegion *region = (GdfRegion *)*(void **)((char *)((GdfFuncNode *)func->body)->field_0 + 0x1c);
    while (region) {
        unsigned int mask = 0xfffdffff;
        if (region->flags & 1) {
            for (GdfConstNode *p = (GdfConstNode *)region->field_30; p; p = p->next)
                p->field_1c &= mask;
            GdfConstNode *p2 = (GdfConstNode *)region->field_34;
            while (p2) {
                p2->field_1c &= mask;
                p2 = p2->next;
            }
        }
        region = region->next;
    }
}
