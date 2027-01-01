// Redirects conditional branches targeting a dead block to the fallback block.
#include "tuple.h"
#include "block.h"
struct tagSYMBOL;
struct tagBLOCK;


struct tagARCLIST {
    void *arc;             // 0x00
};

Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *lbl);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *b);

// @ 0x10043660 forced 0,1,2,3,9,4/5,6,7,8; frame align pad
void __fastcall PtInlRedirectDeadCondBranches(tagBLOCK *from, tagBLOCK *dead, tagBLOCK *dest)
{
    if (!from->preds_c || ((tagARCLIST *)from->preds_c)->arc)
        return;
    Tuple *deadLbl = Tuple::FindNextBB(dead->first, 0x1a);
    if (!deadLbl)
        return;
    Tuple *br = Tuple::FindPrevInstrBB(from->last);
    if (!br)
        return;
    if (!((1 << br->kind) & 0xa0000))
        return;
    Tuple *use = FgIsTransferTarget(br, deadLbl);
    if (!use)
        return;
    Tuple *destLbl = Tuple::FindNextBB(dest->first, 0x1a);
    if (!destLbl)
        destLbl = FgMakeLabelInBlock(newlabel(), dest);
    Tuple::ReplaceBranchTarget(use, destLbl, 1);
}
