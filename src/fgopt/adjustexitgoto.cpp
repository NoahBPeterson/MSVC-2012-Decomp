// FgAdjustJumpToExitGoto (fgopt.obj): a jump to a label whose first instruction is an exit goto.
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"

struct PragmaInfo { int field_0; int code; };
#pragma pack(push, 1)
// The record a branch target operand names: the label stands unaligned at 0x37.
struct BranchTarget { char field_0[0x37]; Tuple *label; };
#pragma pack(pop)

void PogoTupCondToUncondBranch(Tuple *, int);
void FgRemoveBranch(Tuple *);

CHECKED_READ(opcode)

static __forceinline Tuple *TargetOf(Tuple *branch)
{
    return ((BranchTarget *)branch->src->sym24)->label;
}

// Tuple::FindNextInstr's body.
static __forceinline Tuple *NextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)
            return t;
    }
    return 0;
}

// The opcodes in and above the branch range that are not plain conditional or unconditional jumps.
static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsOtherBranch(unsigned op)
{
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

// @ 0x100b3fc0 forced 0,3,1,5,6,10,11,12,31,32,2,7,4/8,9,13,14,15,16,17,18,19,20,21,22,23,24,30,28,25,26,27,29; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
int FgAdjustJumpToExitGoto(Tuple *t)
{
    Tuple *exit = NextInstr(TargetOf(t));
    // Step over the profile marker in front of the goto.
    if (exit && exit->kind == 0x14 && exit->opcode_u32 == 0x58f && ((PragmaInfo *)exit->sym28)->code == 5)
        exit = Tuple::FindNextInstr(exit);
    if (exit && (Read_opcode(exit) == 0x54e || Read_opcode(exit) == 0x54c)) {
        if (t->kind == 0x11 && (t->field_3c != 0 || !IsOtherBranch(t->opcode_u32))) {
            if (tlsContext.profileMode)
                PogoTupCondToUncondBranch(t, 0);
            FgRemoveBranch(t);
            return 1;
        }
        if (Read_opcode(exit) == 0x54c) {
            // The goto returns a value: its assignment comes along.
            Tuple::InsertBefore(t, Tuple::Copy(exit->prev, (tagMEMPOOL)0));
            Tuple::MakeBranch(0x54c, 0, TargetOf(exit), 0, 0, Tuple::InsertBefore, t);
            Tuple::Remove(t, 0);
            return 1;
        }
        if (t->block->kind != 5) {
            Tuple::MakeBranch(0x54e, 0, TargetOf(exit), 0, 0, Tuple::InsertBefore, t);
            t->prev->set_region(Tuple::GetRegion(t));
            Tuple::Remove(t, 0);
            return 1;
        }
    }
    return 0;
}
