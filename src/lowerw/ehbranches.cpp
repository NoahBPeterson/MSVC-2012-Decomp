// Lowering for managed code (lowerw.obj): branches that leave an exception-handling region.
// build: /Zc:wchar_t-
#include "managed.h"

unsigned long MapOpcode(unsigned long);
tagSYMBOL *newlabel();

// The instructions that follow belong to the line of t.
static __forceinline void SetLine(Tuple *t)
{
    tls_dcbc = t->line;
    unsigned short line = Read_line(t);
    if (line)
        tls_dcb0 = tls_dccc->firstLine + line;
}

static __forceinline bool IsGoto(Tuple *t, unsigned long opcode)
{
    if (t->kind != 0x11 || t->label)
        return false;
    if (opcode == 0x54d)
        return false;
    if (opcode <= 0x5bb)
        return true;
    if (opcode >= 0x71d)
        return true;
    return opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af;
}

// @ 0x101b36f0 open 85%
void WvmFinLoEhBranches(Tuple *t)
{
    unsigned long opcode = t->opcode;
    if (opcode == 0x547) {
        t->opcode = MapOpcode(0x627);
        return;
    }
    Tuple *target = t->src->symbol->label;
    Tuple *next = Tuple::FindNextInstr(target);
    if (next && t->ehState == next->ehState)
        return;
    if (IsGoto(t, opcode)) {
        t->opcode = MapOpcode(0x6ae);
    } else if (opcode == 0x66f) {
        Tuple *last = t->next;
        while (last && last->opcode == 0x66f)
            last = last->next;
        if (!IsGoto(last, last->opcode)) {
            SetLine(last);
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(last->prev);
            last = Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, label);
        }
        SetLine(t);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(last, label);
        Tuple::MakeBranch(0x6ae, 0, t->src->symbol->label, 0, 0, Tuple::InsertAfter, label);
        Tuple::ReplaceBranchTarget(t, label, 1);
    } else {
        Tuple::InvertCBranch(t);
        SetLine(t);
        Tuple *branch = Tuple::MakeBranch(0x6ae, 0, target, 0, 0, Tuple::InsertAfter, t);
        Tuple::ReplaceBranchTarget(t, Tuple::FindOrMakeAnAdjacentLabel(branch), 1);
    }
}
