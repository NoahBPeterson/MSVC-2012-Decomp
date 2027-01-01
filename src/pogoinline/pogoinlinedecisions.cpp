// Chooses which calls in a function to inline, within a size limit from the profile.
#include "callgraph.h"
#include "fesymbol.h"
#include "symbol.h"
#include "bitvector.h"

typedef unsigned long BVWORD;
struct BlockNumbers {
    int field_0;
    int field_4;
    unsigned first;
    char field_c[8];
    unsigned char number;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagPOGODATASET {
    tagPOGODATASET *next;
    tagCALLGRAPHNODE *node;
    unsigned long id;
    char field_c[0x10];
    __int64 *counts;
    char field_20[0x20];
    tagBV *partial;
    int field_44;
    tagBV *params;
    int *remainders;
};
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    int field_4;
    int id;
    unsigned short number;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[0xc];
    tagCALLGRAPHCALLSITE *sites;
};
#pragma pack(push, 1)
#pragma pack(pop)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;
tagPOGODATASET *PogoPrepAllocateDataSet(tagCALLGRAPHNODE *, unsigned long);
void PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *);
int PogoInlineDecisionsFunc(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagPOGODATASET *, tagPOGODATASET *, int, int, tagBV *);
// @ 0x1020fc40 forced frame align pad
void PogoInlineDecisions(tagCALLGRAPHNODE *node)
{
    unsigned flags = node->flags;
    if ((flags & 0x10000) || !(flags & 0x2000))
        return;
    FunctionProfile *data;
    unsigned size;
    int limit;
    if (PogoInlineThreshold.value == 50) {
        data = node->profile;
        size = data->size;
        limit = (int)(size * 11.0);
        if (limit < 100)
            limit = 100;
    } else {
        double threshold = PogoInlineThreshold.value;
        float ratio = (float)((double)PogoInlineThreshold.value / 50.0);
        int least = (int)(ratio * 100.0);
        data = node->profile;
        size = data->size;
        limit = (int)(threshold / 5.0 * size);
        if (least > limit)
            limit = least;
    }
    if (size < 9000 && limit > 9000)
        limit = 9000;
    if (limit > 25000)
        limit = 25000;
    if (!data->current)
        node->profile->current = PogoPrepAllocateDataSet(node, -1);
    node->profile->current->id = node->id;
    PogoPrepComputeStaticLiveInstCG(node);
    PogoInlineDecisionsFunc(node, node, node->profile->current, node->profile->current, limit, 0, 0);
}
