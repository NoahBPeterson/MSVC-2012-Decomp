#include "block.h"
class Tuple;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char field_b2_0 : 3;
    unsigned char hasInvariantArgs : 1;
    unsigned char field_b2_4 : 4;
    char field_b3[0x49];
    unsigned flags_fc;
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned flags_3b;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
int InlInvariantArgs(Tuple *call);

// Notes that a call inside a loop passes only arguments the loop does not change.
// @ 0x10107a40 forced 0,1,2,3,8,4,5,6,7
void PtInlProcessCallSiteInvariantArgs(tagBLOCK *block, Tuple *call, tagSYMBOL *callee)
{
    if (callee && (callee->flags_3b & 0x8000)) {
        tagCALLGRAPHNODE *node = callee->node;
        if (node && (node->flags_fc & 0x100) && !node->hasInvariantArgs && block->loopDepth && InlInvariantArgs(call))
            node->hasInvariantArgs = 1;
    }
}
