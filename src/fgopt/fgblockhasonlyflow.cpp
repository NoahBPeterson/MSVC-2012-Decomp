// Whether a block holds nothing but a label and a jump.
#include "tuple.h"
#include "accessors.h"
struct tagREGION;
struct tagPROBEINFO { int field_0; int type; };
struct tagARC;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37
    char field_3b[4];
    int refs;                       // 0x3f
    int field_43;
    unsigned short nonBranch : 1;   // 0x47
    unsigned short field_47_1 : 1;
    unsigned short aligned : 1;
    unsigned short field_47_3 : 13;
};
#pragma pack(pop)
struct tagBLOCK {
    int field_0;
    int number;
    tagARC *preds;                  // 0x08
    char field_c[0x10];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct FlowGraph { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { int field_0[2]; FlowGraph *graph; };
// Whether the branch keeps its condition with it: a compare-and-branch, or one that is more than a jump.
static __forceinline bool IsCompound(Tuple *t)
{
    if (t->field_3c)
        return true;
    return t->opcode == 0x54d || ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d
        && t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af);
}
CHECKED_READ(kind)
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline bool IsMarker(Tuple *t)
{
    return (IsKind(Read_kind(t), 0x14) && t->opcode == 0x58f) || (IsKind(Read_kind(t), 0x16) && t->opcode != 0x598 && t->opcode != 0x599);
}
static __forceinline Tuple *SkipForward(Tuple *t)
{
    while (t && IsMarker(t))
        t = t->next;
    return t;
}
static __forceinline Tuple *SkipBack(Tuple *t)
{
    while (t && IsMarker(t))
        t = t->prev;
    return t;
}
// @ 0x10189450 forced 0,7,1,3,8,15,9,11,16,19,38,39,20,21,22,23,29,36,30,32,37~,17,18,12,13,14,31~,2,6,10~,33,34,35/4,5,24,25,26,27,28
unsigned char FgBlockHasOnlyFlow(tagBLOCK *block)
{
    Tuple *first = SkipForward(block->first->next);
    Tuple *last = SkipBack(block->last->prev);
    if (first == last && IsKind(Read_kind(first), 0x1a))
        return 1;
    if (IsKind(Read_kind(first), 0x1a) && IsKind(Read_kind(last), 0x11) && !IsCompound(last) && SkipForward(first->next) == last)
        return 1;
    return 0;
}
