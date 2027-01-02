#include "arc.h"
#include "block.h"
class Tuple;
#include "tuple.h"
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
char *getmem(unsigned pool, unsigned size);

// Copies the profile counts of a switch's edges to the switch and its cases.
// @ 0x10191e30 forced 0,1,7,2,6,3,4,5,8,16,17,18,9,15,10,14,11,12,13
void BpAnnotateSwitchTuple(Tuple *t, tagBLOCK *block)
{
    if (t->defaultLabel) {
        for (tagARC *e = block->succs; e; e = e->nextOut)
            if (e->destination == t->defaultLabel->labelBlock) {
                if (!t->info)
                    t->info = (tagSWITCHINFO *)getmem(0, sizeof(SwitchInfo));
                SwitchInfo *info = (SwitchInfo *)t->info;
                info->count = e->probabilityLo;
                info->probability = e->probabilityHi;
            }
    }
    for (Case *c = (Case *)t->cases; c; c = c->next)
        for (tagARC *e = block->succs; e; e = e->nextOut)
            if (e->destination == c->label->labelBlock) {
                if (!c->info)
                    c->info = (CaseInfo *)getmem(0, sizeof(CaseInfo));
                CaseInfo *info = c->info;
                info->count = e->probabilityLo;
                info->probability = e->probabilityHi;
            }
}
