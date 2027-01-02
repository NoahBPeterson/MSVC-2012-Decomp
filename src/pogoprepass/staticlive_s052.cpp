// Static live-instruction analysis of a call-graph node and its data set.
#include "callgraph.h"
struct tagPOGODATASET {
    char field_0[0x30];
    int field_30;
};


#pragma pack(push, 1)
#pragma pack(pop)

void __fastcall PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);

// @ 0x10218600 exact
void __fastcall PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *node)
{
    PogoPrepComputeStaticLiveInstDS(node, node->profile->ds);
    node->liveInstructions = node->profile->ds->field_30;
}
