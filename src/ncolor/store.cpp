// Combining store regions into a lifetime's list.
#include "ncollifetime.h"
#include "fleet/ncolor_s003.h"

// A region in a lifetime's list.
struct StoreRegion {
    StoreRegion *next;                              // 0x0
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    tagNCOLTUPNUMLIST *uses;                                  // 0x18
};

// @ 0x10221590 exact
void NColCombineStoreRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned position)
{
    StoreRegion *cur = (StoreRegion *)life->regions;
    StoreRegion *prev = 0;
    while (cur) {
        if (cur->field_14 == 0 && cur->uses->position == position && cur->uses->next == 0)
            break;
        prev = cur;
        cur = cur->next;
    }
    if (cur) {
        if (!prev)
            life->regions = (tagNCOLREGION *)cur->next;
        else
            prev->next = cur->next;
        tagNCOLTUPNUMLIST *before = 0;
        tagNCOLTUPNUMLIST *q = region->uses;
        while (q) {
            if (q->position > position)
                break;
            before = q;
            q = q->next;
        }
        tagNCOLTUPNUMLIST *use = cur->uses;
        if (before) {
            use->next = before->next;
            before->next = use;
        } else {
            use->next = region->uses;
            region->uses = use;
        }
    }
}
