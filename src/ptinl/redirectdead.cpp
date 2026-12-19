// Redirects conditional branches targeting a dead block to the fallback block.
struct tagSYMBOL;
struct tagBLOCK;

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    static Tuple *__fastcall FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *branch, Tuple *label, int flag);
};

struct tagARCLIST {
    void *arc;             // 0x00
};

struct tagBLOCK {
    char pad_00[0x0c];
    tagARCLIST *preds;     // 0x0c
    char pad_10[0x0c];
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};

Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *lbl);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *b);

// @ 0x10043660 open 92% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot and the transfer check moved to cold
void __fastcall PtInlRedirectDeadCondBranches(tagBLOCK *from, tagBLOCK *dead, tagBLOCK *dest)
{
    if (!from->preds || from->preds->arc)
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
