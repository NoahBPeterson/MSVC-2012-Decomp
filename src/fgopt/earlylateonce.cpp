// One pass of the flow optimisations that run early and late: the label at the head of each block and the branch at
// its end. A block that changed is looked at again.
#include "func.h"
#include "fesymbol.h"
#include "bottomup.h"
#include "block.h"
#include "context.h"
#include "symbol.h"
class Tuple;
struct tagCALLGRAPHNODE { char field_0[0x50]; BottomUpInformation bottomUp; };
#pragma pack(push, 1)
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
int FgCantCoalesceLabel(Tuple *);
unsigned char FgRemoveLabelIfUnused(Tuple *);
int FgTransferLabelRefs(Tuple *, Tuple *);
int FgRemoveJumpToNextInstr(Tuple *, Tuple **);
int FgRemoveChainCondUncondBranches(Tuple *);
int FgFixInvertedBranches(Tuple *);
#include "accessors.h"
CHECKED_READ(node)
CHECKED_READ(symbol)

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline Tuple *TargetLabel(Tuple *jump)
{
    return Read_symbol(jump->src)->label;
}
// A plain jump: no condition, and an opcode that only transfers control.
static __forceinline bool IsJump(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode_u32;
    return op != 0x54d && (op <= 0x5bb || IsBranchOpcode(op));
}
static __forceinline unsigned HasInfo(tagSYMBOL *sym)
{
    unsigned v = sym->hasInfo;
    __assume(sym != 0);
    return v;
}
static __forceinline unsigned NonBranch(tagSYMBOL *sym)
{
    unsigned v = sym->nonBranch;
    __assume(sym != 0);
    return v;
}
// True for a function whose own information says that it never returns.
static __forceinline bool KnownNoReturn(tagSYMBOL *sym)
{
    return (sym->flags & 0x80) || sym->storage == 4 && HasInfo(sym) && Read_node(sym)->bottomUp.get_ipIsNoReturn();
}

// @ 0x100b2f40 forced 0,1,2,58,61,41,32,33,34,35,36,37,38,39,42,28,29,59,30,31,6,7,8,3,13,4,9,10,11,12,15,16,17,18,19,20,21,22,23,24,62,63,40~,70,71,5,25,49,50,51,14,60,52,53,54,55,56,57/43,44,45,46,47,48,26,27,64,65,66,67,68,69,72,73,74,75,76,77; counts entry=100 bi@69.0=0:0:0 fill; speed off; reg call ecx
unsigned FgDoEarlyLateFlowOptsOnce(tagFUNC *func)
{
    unsigned total = 0;
    tagBLOCK *next;
    for (tagBLOCK *block = func->graph->head->next; block; block = next) {
        unsigned changed = 0;
        next = block->next;
        Tuple *label = block->first->next;
        if (label->kind == 0x1a) {
            if (!FgCantCoalesceLabel(label) && FgRemoveLabelIfUnused(label))
                changed++;
            else {
                Tuple *refs = label->src;
                if (refs) {
                    Tuple *jump = Tuple::FindNextInstr(label);
                    if (jump && jump->kind == 0x11 && IsJump(jump) && Tuple::HasBranchLabel(jump)
                        && TargetLabel(jump) != label && !(jump->flags & 8)) {
                        // Past every reference that may move; what is left is one that may not.
                        while (refs && !(((Tuple *)(unsigned long)refs->type)->flags & 8))
                            refs = refs->next;
                        if (!refs) {
                            if (NonBranch(label->labelSym)) {
                                if (!FgCantCoalesceLabel(TargetLabel(jump))) {
                                    Tuple::MoveBefore(TargetLabel(jump), label);
                                    FgTransferLabelRefs(TargetLabel(jump), label);
                                    changed++;
                                }
                            } else {
                                if (FgTransferLabelRefs(label, TargetLabel(jump))) {
                                    Tuple *call = Tuple::FindPrevInstr(jump);
                                    if (call && call->kind == 0xe) {
                                        tagSYMBOL *callee = Tuple::GetCallFeSym(call);
                                        if (callee && KnownNoReturn(callee))
                                            Tuple::RemoveBranch(jump);
                                    }
                                }
                                changed++;
                            }
                        }
                    }
                }
            }
        }
        Tuple *last = block->last->prev;
        switch (last->kind) {
        case 0x11:
            if (IsJump(last) && FgRemoveDeadCodeAfterBranchOrReturn(func, last))
                changed++;
            else if (Tuple::HasBranchLabel(last) && !(last->flags & 8)) {
                if (FgRemoveJumpToNextInstr(last, 0))
                    changed++;
                else if (State()->optimizing && !FWvmSafe.value && !IsJump(last)) {
                    if (FgRemoveChainCondUncondBranches(last))
                        changed++;
                    else if (FgFixInvertedBranches(last))
                        changed++;
                }
            }
            break;
        case 0x13:
            if (FgRemoveDeadCodeAfterBranchOrReturn(func, last))
                changed++;
            break;
        }
        if (changed) {
            total += changed;
            next = block;
        }
    }
    return total;
}
