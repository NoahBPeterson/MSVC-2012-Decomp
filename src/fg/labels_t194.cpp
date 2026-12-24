// build: ltcg
// Label, scope-goto and transfer rewriting in the flow graph.
#include "flowblocks.h"

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagSYMBOL;

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short hasNonBranchRefs : 1;            // 0x47
    unsigned short field_47_1 : 1;
    unsigned short keep : 1;
    unsigned short field_47_3 : 1;
    unsigned short field_47_4 : 1;
};
#pragma pack(pop)

tagSYMBOL *__fastcall newlabel();
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
void __fastcall FgTransferLabelRefsNoRemove(Tuple *, Tuple *);
void __fastcall FgCoalesceNBRefs(Tuple *, Tuple *);
int __fastcall FgCantCoalesceLabel(Tuple *);

// Its body stands here because the link knows that it leaves edx alone.
__declspec(noinline) Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *target)
{
    switch (t->kind) {
    case 0x11: {
        Tuple *src = t->src;
        int label = src->kind == 4 ? src->field_24 : 0;
        return label == target->field_2c ? t : nullptr;
    }
    case 0x13: {
        if (target == t->condSetterList)
            return t;
        for (Tuple *p = (Tuple *)t->field_40; p; p = p->next) {
            if (target == p->prev)
                return p;
        }
        return nullptr;
    }
    }
    return nullptr;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char v = t->kind;
    __assume(t != 0);
    return v;
}

static __forceinline int TransferMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;            // kinds 0x11 and 0x13: branch and switch
    if (!mask)
        return 0;
    return mask;
}

// transfer is not set when the first instruction looked at is no transfer; the original's code shows the same.
// @ 0x100470c0 forced 0,1,10,11,2,3,4,5,7,8,9,6,13,14/12; counts entry=1000 bi@5.0=0:0:0 bi@17.0=0:0:0 fill; speed off; frame align pad
void __fastcall FgRedirectTransfer(tagFUNC *func, tagARC *arc, tagBLOCK *block)
{
    tagBLOCK *source = arc->source;
    Tuple *label = Tuple::FindNextBB(arc->destination->marker, KIND_LABEL);
    Tuple *t = source->last;
    while (t && !TransferMask(t))
        t = t->prev;
    Tuple *transfer;
    while ((1 << t->kind) & 0xa0000) {
        transfer = FgIsTransferTarget(t, label);
        if (transfer)
            break;
        do                                          // (the volatile read keeps the byte in memory for the compare)
            t = t->prev;
        while (((volatile Tuple *)t)->kind == 0x1b);
    }
    Tuple *target = Tuple::FindNextBB(block->marker, KIND_LABEL);
    if (!target)
        target = FgMakeLabelInBlock(newlabel(), block);
    if (transfer)
        Tuple::ReplaceBranchTarget(transfer, target, 0);
    else
        FgMakeGoto(target, source->last);
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline bool IsPlainBranch(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

// @ 0x1016bfb0 forced 0,1,2,3,4,10,20,11,19/5,6,7,8,9,12,13,14,15,16,17,18; spill k1357; reg _t$1 edx; spill k1821; reg s22 ecx
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *func, tagARC *arc, tagBLOCK *a, tagBLOCK *b, tagBLOCK **)
{
    tagBLOCK *airlock = FgInsertAirlockBlock(func, arc, a, b);
    tagBLOCK *before = airlock->prev;
    Tuple *t = Tuple::FindPrevInstrBB(before->last);
    if (t && t->kind == 0x11 && IsPlainBranch(t) && t->prev->kind == 0x11 && !IsPlainBranch(t->prev)) {
        FgSplitBlock(func, before, t);
        GrDeleteEdge((tagGRAPH *)func->graph, GrFindEdge((tagGRAPHNODE *)before, (tagGRAPHNODE *)b));
        FgAddArc(func, before, before->next);
        FgAddArc(func, before->next, b);
    }
    return airlock;
}

static __forceinline bool KeepLabel(Tuple *t)
{
    unsigned v = ((LabelInfo *)t->field_2c)->keep;
    __assume(t != 0);
    return v != 0;
}
static __forceinline bool Label4(Tuple *t)
{
    unsigned v = ((LabelInfo *)t->field_2c)->field_47_4;
    __assume(t != 0);
    return v != 0;
}

// @ 0x100b2b10 forced 0,1,5,6,7,10,11,13,14,15,2,3,4,8,9,12; frame align pad
void __fastcall FgCoalesceLabelGroup(Tuple *first, Tuple *last, Tuple *label)
{
    if (first == label) {
        first = first->next;
    } else {
        if (last == label)
            last = last->prev;
        Tuple::MoveBefore(first, label);
    }
    Tuple *stop = last->next;
    Tuple *volatile end = stop;                     // read again from the stack at the loop's end, as the original does
    Tuple *next;
    if (first == stop)
        return;
    Tuple *t = first;
    do {
        next = t->next;
        if (t->kind == KIND_LABEL) {
            if (KeepLabel(t)) {
                ((LabelInfo *)label->field_2c)->keep = 1;
                if (Label4(t))
                    ((LabelInfo *)label->field_2c)->field_47_4 = 1;
            }
            FgTransferLabelRefsNoRemove(t, label);
            if (!FgCantCoalesceLabel(t)) {
                if (((LabelInfo *)t->field_2c)->hasNonBranchRefs)
                    FgCoalesceNBRefs(t, label);
                else
                    Tuple::RemoveLabel(t);
            }
        }
        t = next;
    } while (t != end);
}
