// Lowering for managed code (lowerw.obj): branches that leave an exception-handling region.
// build: ltcg /Zc:wchar_t-
#include "managed.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
unsigned long MapOpcode(unsigned long);
tagSYMBOL *newlabel();

// The thread's compiler state, from where the link puts it in this file.
struct ThreadState {
    char field_90[0xdcb0 - 0x90];
    int line;                               // tls_dcb0: the current line of the file
    char field_dcb4[8];
    int functionLine;                       // tls_dcbc: the same, counted from the first line of the function
    char field_dcc0[0xc];
    tagFUNC *function;                      // tls_dccc
};
extern __declspec(thread) ThreadState tls_90;

// The instructions that follow belong to the line of t. The original reads the line twice.
static __forceinline void SetLine(Tuple *t)
{
    tls_90.functionLine = t->line;
    _ReadWriteBarrier();
    unsigned short line = t->line;
    if (line)
        tls_90.line = tls_90.function->firstLine + line;
}

static __forceinline bool IsGotoOpcode(unsigned long opcode)
{
    if (opcode == 0x54d)
        return false;
    if (opcode <= 0x5bb)
        return true;
    if (opcode >= 0x71d)
        return true;
    return opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af;
}

static __forceinline bool IsGoto(Tuple *t)
{
    return t->kind == 0x11 && !t->label && IsGotoOpcode(t->opcode);
}

// The next instruction; its caller knows that it leaves edx and memory alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    do
        t = t->next;
    while (t && !(t->flags & TUPLE_IS_INSTR));
    return t;
}

// @ 0x101b36f0 forced 0,2,3,37,38,4,5,6,13/1,7,8,9,10,11,12,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36; spill k0; reg t430 ecx; reg t445 edx; reg __tls_array$1#2 edx; reg t431 ecx; order 16 3 < 4
void WvmFinLoEhBranches(Tuple *t)
{
    if (t->opcode == 0x547) {
        t->opcode = MapOpcode(0x627);
        return;
    }
    Tuple *target = t->src->symbol->label;
    Tuple *next = Tuple::FindNextInstr(target);
    if (next && t->ehState == next->ehState)
        return;
    if (t->kind == 0x11 && !t->label && (t->opcode == 0x627 || IsGotoOpcode(t->opcode))) {
        t->opcode = MapOpcode(0x6ae);
    } else if (t->opcode == 0x66f) {
        Tuple *last = t->next;
        while (last && last->opcode == 0x66f)
            last = last->next;
        if (!IsGoto(last)) {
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
        Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(branch);
        Tuple::ReplaceBranchTarget(t, label, 1);
    }
}
