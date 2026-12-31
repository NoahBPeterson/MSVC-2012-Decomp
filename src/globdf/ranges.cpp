// globdf.obj: updating availability across a range of blocks.
#include "block.h"


void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block);

template <int B>
void GdfUpdateAvail(tagBLOCK *block, unsigned char *changed);

// @ 0x1018dd00 forced frame align pad
void GdfUpdateRangeAvail(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *end = last->next;
    tagBLOCK *p = first;
    while (p != end) {
        GdfCalcGenKillForAvail(p);
        p = p->next;
    }
    unsigned char changed;
    do {
        end = last->next;
        changed = 0;
        for (p = first; p != end; p = p->next)
            GdfUpdateAvail<1>(p, &changed);
    } while (changed);
}
