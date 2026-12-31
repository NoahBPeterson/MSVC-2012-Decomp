// Whether a label is reached from one place only: by falling through, or by the conditional branch just before it that does not target it.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    int field_24;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0xc];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
    char field_8[8];
    unsigned pool;
    int field_14;
    unsigned arcSize;
    int field_1c;
    tagARC *freeArc;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned firstLine;
};
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int refs;
    char field_43[4];
    unsigned short flags;
};
#pragma pack(pop)
// Whether a branch tuple is a conditional jump (or one of the few opcodes that count as one).
static __forceinline bool IsCondJump(Tuple *t)
{
    if (t->field_3c)
        return false;
    unsigned op = t->opcode;
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
// @ 0x100b4840 forced 0,2,3,4,5,6,7,8,14,15,16,17,18,19,1/9,10,11,12,13
unsigned char __fastcall FgOnePathToLabel(Tuple *t)
{
    LabelSym *label = (LabelSym *)t->field_2c;
    if (Bit(label->flags, 0))
        return 0;
    if (label->refs == 1) {
        Tuple *prev = Tuple::FindPrevLabelOrInstrBB(t);
        if (prev) {
            if (prev->kind == 0xf)
                return 1;
            if (prev->kind == 0x11 && IsCondJump(prev)
                && (!Tuple::HasBranchLabel(prev) || ((LabelSym *)prev->src->sym)->target != t))
                return 1;
        }
    }
    return 0;
}
