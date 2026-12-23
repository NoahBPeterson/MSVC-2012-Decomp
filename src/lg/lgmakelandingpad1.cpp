// build: ltcg
// Gives a loop a landing pad block in front of its header, splitting the edge into the loop.
#include "tuple.h"
struct tagLOOP;
struct tagARC;
struct BlockList {
    struct tagBLOCK *block;
    BlockList *next;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    int field_8;
    tagARC *preds;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    char field_24[0xac - 0x24];
    tagLOOP *loop;
    char field_b0[0xbc - 0xb0];
    unsigned char profiled;
    unsigned char field_bd;
    unsigned short field_be;
    char field_c0[0xd0 - 0xc0];
    __int64 count;
};
struct tagLOOP {
    int field_0;
    int field_4;
    tagLOOP *parent;
    tagBLOCK *field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;
    tagBLOCK *field_18;
    tagBLOCK *field_1c;
    int field_20;
    BlockList *exits;
    char field_28[0x4c - 0x28];
    unsigned flags;
};
struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    tagBLOCK *block;
    int field_10;
    int field_14;
    __int64 count;
    unsigned char counted;
    char field_21[3];
    int field_24;
};
struct tagGRAPH;
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
struct tagGRAPHEDGE;
struct tagGRAPHNODE {
    char field_0[0xc];
    tagGRAPHEDGE *edges;
};
struct tagGRAPHEDGE {
    tagGRAPHEDGE *next;
    int field_4[2];
    tagGRAPHNODE *to;
    int field_10;
    int field_14;
    __int64 count;
    unsigned char counted;
    char field_21[3];
    int field_24;
};
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagGRAPHEDGE *GrAddEdge(tagGRAPH *, tagGRAPHNODE *, tagGRAPHNODE *);
void FgDeleteArcBlks(tagBLOCK *, tagBLOCK *, tagFUNC *);
static __forceinline void InitEdge(tagGRAPHEDGE *e, tagBLOCK *b)
{
    e->field_24 = -1;
    e->field_10 = 0;
    e->counted = 0;
    e->count = 0;
    if (b->profiled) {
        e->count = b->count;
        e->counted = 1;
    }
}
// The real body, so that the caller knows which registers it leaves alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagGRAPHEDGE *edge = from->edges; edge; edge = edge->next)
        if (edge->to == to)
            return edge;
    return 0;
}
// @ 0x10106440 forced 0,1,2,5,6,12,14,16,18,3,4,17/7,8,9,10,11,13,15; frame align pad
int LgMakeLandingPad1(tagLOOP *loop, tagFUNC *func)
{
    if (!loop || (loop->flags & 1))
        return 0;
    tagBLOCK *header = loop->header;
    tagBLOCK *prev = header->prev;
    if (prev->first->next == prev->last) {
        tagBLOCK *before = prev->prev;
        if (before->loop == loop->parent) {
            loop->field_c = before;
            loop->field_10 = prev;
            prev->flags |= 0x8000000;
            return 0;
        }
    }
    tagBLOCK *pad;
    if (GrFindEdge((tagGRAPHNODE *)prev, (tagGRAPHNODE *)header))
        pad = FgSplitBlock(func, prev, header->first);
    else {
        pad = FgSplitBlock(func, prev, Tuple::FindPrevInstrBB(header->first));
        header = 0;
        for (tagARC *a = prev->preds; a; a = a->next)
            if (a->block->loop == loop)
                header = a->block;
    }
    pad->loop = loop->parent;
    FgDeleteArcBlks(prev, header, func);
    InitEdge(GrAddEdge(func->graph, (tagGRAPHNODE *)prev, (tagGRAPHNODE *)pad), pad);
    InitEdge(GrAddEdge(func->graph, (tagGRAPHNODE *)pad, (tagGRAPHNODE *)header), pad);
    loop->field_10 = pad;
    pad->flags |= 0x8000000;
    loop->field_c = prev;
    return 1;
}
