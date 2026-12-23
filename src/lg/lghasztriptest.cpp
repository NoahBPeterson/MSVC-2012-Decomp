// build: ltcg
// Whether the branch that ends a block tests a loop's trip count and leaves to the loop's parent.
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
#pragma pack(push, 1)
struct tagLABELINFO {
    char field_0[0x28];
    tagBLOCK *block;
};
struct tagSYM {
    char field_0[0x37];
    tagLABELINFO *label;
};
#pragma pack(pop)
enum POGOBRANCHSTATUS { POGO_NONE };
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
int PogoBranchStatusIsUncond(POGOBRANCHSTATUS);
int PogoZTripBranchIsDead(Tuple *);
struct TlsState {
    char field_0[0x1073c];
    int pogoMode;
};
__declspec(thread) TlsState tls_0;
static __forceinline int IsCondJump(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}
__declspec(noinline) int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}
// @ 0x1004a810 forced 0,2,10,11,14,15,19,20,16,17,18,3,4,1/5,6,7,8,9,12,13; frame align pad
int LgHasZtripTest(tagLOOP *loop, tagBLOCK *block)
{
    Tuple *t = block->last->prev;
    if (t->kind != 0x11)
        return 0;
    if (t->field_3c == 0 && !IsCondJump(t->opcode))
        return 0;
    if (t->flags & 8)
        return 0;
    if (tls_0.pogoMode == 2 && t->opcode != 0x54d && PogoBranchStatusIsUncond(PogoGetBranchStatus((tagPROBEINFO *)t->field_28)))
        return 0;
    tagLOOP *target = t->src->sym->label->block->loop;
    if (LgIsParentLoop(target, loop))
        return 0;
    if (!loop->parent || target == loop->parent)
        return 1;
    if (tls_0.pogoMode == 2 && PogoZTripBranchIsDead(t))
        return 1;
    return 0;
}
