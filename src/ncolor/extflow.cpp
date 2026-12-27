// Check the incoming edges of the blocks after the range's entry block.
#include "context.h"
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagBLOCK;
struct tagEDGE {
    tagEDGE *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad[8];
    tagEDGE *preds;
    char pad_c[0xac];
    unsigned cluster;
};
struct BlockData {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

// @ 0x100c8bd0 forced 0,15,16,1,2,3,4,5,11,12,13,6,7,8,9,10,14
int __fastcall NColExternalFlowEntersRange(unsigned lo, unsigned hi, tagNCOLTUPRGN *range)
{
    unsigned first = tlsContext.blockOf[lo] + 1;
    unsigned last = tlsContext.blockOf[hi];
    for (unsigned i = first; i <= last; ++i) {
        for (tagEDGE *edge = tlsContext.blocks[i]->preds; edge; edge = edge->nextPred) {
            unsigned pos = tlsContext.blockData[edge->from->cluster + 1].start - 1;
            if (pos < lo || pos > hi) {
                tagNCOLTUPRGN *r = range;
                for (; r; r = r->next)
                    if (pos >= r->start && pos <= r->end)
                        break;
                if (!r)
                    return 1;
            }
        }
    }
    return 0;
}
