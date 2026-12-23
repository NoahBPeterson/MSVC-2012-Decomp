// Splits a sink block off a loop's single exit so code can be sunk out of the loop.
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
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
static __forceinline void CopyCount(tagARC *arc, tagBLOCK *b)
{
    if (b->profiled) {
        arc->count = b->count;
        arc->counted = 1;
    }
}
// @ 0x10106ae0 forced 0,1,2,3,4,5,6,7,9,11,13,12/8,10; frame align pad
int LgMakeSinkPad1(tagLOOP *loop, tagFUNC *func)
{
    if (!loop || (loop->flags & 1))
        return 0;
    BlockList *exits = loop->exits;
    if (!exits || exits->next)
        return 0;
    tagBLOCK *only = exits->block;
    tagBLOCK *exit = loop->field_18;
    if (only != exit)
        return 0;
    Tuple *last = only->last->prev;
    if ((last->flags & 1) && !Tuple::HasFallThrough(last))
        return 0;
    tagBLOCK *next = exit->next;
    tagBLOCK *pad = FgSplitBlock(func, exit, next->first);
    pad->field_be = next->field_be;
    pad->loop = loop->parent;
    GrDeleteEdge(func->graph, GrFindEdge((tagGRAPHNODE *)exit, (tagGRAPHNODE *)next));
    CopyCount(FgAddArc(func, exit, pad), pad);
    CopyCount(FgAddArc(func, pad, next), pad);
    pad->flags |= 0x10000000;
    loop->field_1c = pad;
    return 1;
}
