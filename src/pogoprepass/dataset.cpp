// Locating a call-graph node's data set by its id.
#include "callgraph.h"
struct tagPOGODATASET {
    tagPOGODATASET *next;
    int field_4;
    unsigned long id;
};


// The pointer sits at an unaligned offset in this node.
#pragma pack(push, 1)
#pragma pack(pop)

// @ 0x10218f50 exact
tagPOGODATASET *__fastcall PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long id)
{
    for (tagPOGODATASET *ds = node->profile->first; ds; ds = ds->next) {
        if (ds->id == id)
            return ds;
    }
    return 0;
}
