#include "block.h"
class Tuple;
struct tagARC {
    tagARC *next;
    int field_4;
    tagBLOCK *from;
    tagBLOCK *to;
    char field_10[0x18];
    int count;
    int probability;
};
struct SwitchInfo {
    char field_0[0x30];
    int count;
    int probability;
    char field_38[0x18];
};
struct CaseInfo {
    int count;
    int probability;
    char field_8[0x18];
};
struct Case {
    int field_0;
    Case *next;
    char field_8[0x10];
    Tuple *label;
    int field_1c;
    CaseInfo *info;
};
class Tuple {
public:
    char field_0[0x28];
    union {
        tagBLOCK *block;
        SwitchInfo *info;
    };
    char field_2c[0x10];
    Tuple *defaultLabel;
    Case *cases;
};
char *getmem(unsigned pool, unsigned size);

// Copies the profile counts of a switch's edges to the switch and its cases.
// @ 0x10191e30 forced 0,1,7,2,6,3,4,5,8,16,17,18,9,15,10,14,11,12,13
void BpAnnotateSwitchTuple(Tuple *t, tagBLOCK *block)
{
    if (t->defaultLabel) {
        for (tagARC *e = block->succs; e; e = e->next)
            if (e->to == t->defaultLabel->block) {
                if (!t->info)
                    t->info = (SwitchInfo *)getmem(0, sizeof(SwitchInfo));
                SwitchInfo *info = t->info;
                info->count = e->count;
                info->probability = e->probability;
            }
    }
    for (Case *c = t->cases; c; c = c->next)
        for (tagARC *e = block->succs; e; e = e->next)
            if (e->to == c->label->block) {
                if (!c->info)
                    c->info = (CaseInfo *)getmem(0, sizeof(CaseInfo));
                CaseInfo *info = c->info;
                info->count = e->count;
                info->probability = e->probability;
            }
}
