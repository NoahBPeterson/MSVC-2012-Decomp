// Chooses which calls in a function to inline, within a size limit from the profile.
typedef unsigned long BVWORD;
struct tagBV {
    void *words;
    unsigned char pool;
};
struct BlockNumbers {
    int field_0;
    int field_4;
    unsigned first;
    char field_c[8];
    unsigned char number;
};
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned bits;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
    char field_5c[0x52];
    unsigned field_ae;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *owner;
};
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
struct PogoNodeData {
    char field_0[8];
    tagPOGODATASET *first;
    int field_c;
    tagPOGODATASET *current;
    int field_14;
    unsigned callees;
    tagBV *indirect;
    char field_20[0x18];
    tagSYMBOL **symbols;
    char field_3c[0x1c];
    struct tagFLOWGRAPH *graph;
    unsigned size;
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
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[8];
    tagCALLGRAPHEDGE *callees;
    char field_10[0x8e];
    PogoNodeData *data;
    char field_a2[0x25];
    unsigned long id;
    char field_cb[8];
    int depth;
    char field_d7[0x25];
    union { unsigned flags; struct { unsigned char field_fc; unsigned char field_fd; unsigned char field_fe; }; };
};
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
    PogoNodeData *data;
    unsigned size;
    int limit;
    if (PogoInlineThreshold.value == 50) {
        data = node->data;
        size = data->size;
        limit = (int)(size * 11.0);
        if (limit < 100)
            limit = 100;
    } else {
        double threshold = PogoInlineThreshold.value;
        float ratio = (float)((double)PogoInlineThreshold.value / 50.0);
        int least = (int)(ratio * 100.0);
        data = node->data;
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
        node->data->current = PogoPrepAllocateDataSet(node, -1);
    node->data->current->id = node->id;
    PogoPrepComputeStaticLiveInstCG(node);
    PogoInlineDecisionsFunc(node, node, node->data->current, node->data->current, limit, 0, 0);
}
