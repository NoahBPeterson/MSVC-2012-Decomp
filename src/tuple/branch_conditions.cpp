#include "tuple.h"
#include "context.h"
extern const unsigned char TupCCReverse[], TupCCInverse[];
void LoInvertCBranch(Tuple *);
void WvmLoCorrectCBranch(Tuple *);
void LoCorrectCBranch(Tuple *, unsigned char);
void PogoTupReverseCBranch(Tuple *);

// A checked setter: with the assertion the new condition keeps a register of its own, and the old one is copied.
static __forceinline void SetCondition(Tuple *branch, unsigned char condition)
{
    __assume(condition < 0x20);
    branch->cc = condition;
}

static __forceinline void SetSense(Tuple *branch, unsigned char sense) { __assume(sense <= 1); branch->sense = sense; }

// @ 0x10048330 forced 0,3/1,2
void Tuple::InvertCBranchCondCode(Tuple *branch)
{
    LoInvertCBranch(branch);
    SetCondition(branch, TupCCInverse[branch->cc]);
    if (branch->opcode_u32 > 0x5bb && branch->opcode_u32 < 0x71d)
        WvmLoCorrectCBranch(branch);
    SetSense(branch, !branch->sense);
}

// @ 0x101863a0 forced 0,2,5,3,4,1
void Tuple::ReverseCBranch(Tuple *branch)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->profileMode)
        PogoTupReverseCBranch(branch);
    if (branch->opcode_u32 < 0x4f5 && branch->opcode_u32 > 0)
        LoCorrectCBranch(branch, TupCCReverse[branch->cc]);
    SetCondition(branch, TupCCReverse[branch->cc]);
}

// @ 0x10106390 forced 0,9,10,12,1,2,3,13,14,11~,4,5,6,7,8~
int Tuple::HasFallThrough(Tuple *t)
{
    if (t->kind == 0x11 && !t->condSetterList && t->opcode_u32 != 0x54d) {
        unsigned op = t->opcode_u32;
        if (op <= 0x5bb || op == 0x627 || op >= 0x71d ||
            op == 0x63f || op == 0x6ae || op == 0x6af)
            return 0;
    }
    if (t->kind == 0x13 || (!tlsContext.inlining && t->kind == 0xf))
        return 0;
    return 1;
}

// @ 0x10183b00 forced 0,2,3,10,1,4,5,9,6,8,7
void Tuple::ReplaceSwitchCaseTarget(Tuple *item, Tuple *target, int replaceAll)
{
    Tuple *old;
    if (item->kind == 0x13) {
        old = item->condSetterList;
        RemoveFromBranchList(old, item);
        item->condSetterList = target;
    } else {
        old = item->prev;
        RemoveFromBranchList(old, item);
        item->prev = target;
    }
    AddToBranchList(target, item);
    if (replaceAll) {
        Tuple *p = item->kind == 0x13 ? item->cases : item->next;
        for (; p; p = p->next) {
            if (p->prev == old) {
                RemoveFromBranchList(old, p);
                p->prev = target;
                AddToBranchList(target, p);
            }
        }
    }
}
