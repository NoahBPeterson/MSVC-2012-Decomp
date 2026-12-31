// Annotating a flow graph's branches with taken/not-taken counts.
#include "block.h"
struct tagARC {
    char field_0[0x16];
    unsigned char flags;
};


struct tagFLOWGRAPH {
    tagBLOCK *first;
};

struct ProbeInfo {
    char field_0[0x18];
    int countLow;
    int countHigh;
};

struct tagPROBEINFO;
void __fastcall PogoAnnotateBranchInfo(tagPROBEINFO *info, __int64 count1, __int64 count2);
void __fastcall PogoTakenNotTaken(tagBLOCK *block, tagARC **out1, tagARC **out2);

// @ 0x10217d30 exact
void __fastcall PogoPrepAnnotateBranches(tagFLOWGRAPH *fg)
{
    tagARC *counts1, *counts2;
    for (tagBLOCK *b = fg->first; b; b = b->next) {
        void *info = b->field_24;
        if (*(int *)((char *)info + 0x18) != 0)
            continue;
        tagARC *arc = (tagARC *)*(void **)((char *)info + 8);
        if (arc->flags & 0x10)
            continue;
        PogoTakenNotTaken(b, &counts1, &counts2);
        ProbeInfo *p1 = (ProbeInfo *)counts1, *p2 = (ProbeInfo *)counts2;
        PogoAnnotateBranchInfo((tagPROBEINFO *)arc, *(unsigned __int64 *)&p1->countLow, *(unsigned __int64 *)&p2->countLow);
    }
}
