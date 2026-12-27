#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e;
    unsigned char condition : 5;
    unsigned char sense : 1;
    unsigned char field_f : 2;
    char field_10[8];
    Tuple *target;
    char field_1c[0x20];
    Tuple *defaultTarget, *cases;

    static void InvertCBranchCondCode(Tuple *);
    static void ReverseCBranch(Tuple *);
    static int HasFallThrough(Tuple *);
    static void ReplaceSwitchCaseTarget(Tuple *, Tuple *, int);
    static void RemoveFromBranchList(Tuple *, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
};
extern const unsigned char TupCCReverse[], TupCCInverse[];
void LoInvertCBranch(Tuple *);
void WvmLoCorrectCBranch(Tuple *);
void LoCorrectCBranch(Tuple *, unsigned char);
void PogoTupReverseCBranch(Tuple *);

// A checked setter: with the assertion the new condition keeps a register of its own, and the old one is copied.
static __forceinline void SetCondition(Tuple *branch, unsigned char condition)
{
    __assume(condition < 0x20);
    branch->condition = condition;
}

static __forceinline void SetSense(Tuple *branch, unsigned char sense) { __assume(sense <= 1); branch->sense = sense; }

// @ 0x10048330 forced 0,3/1,2
void Tuple::InvertCBranchCondCode(Tuple *branch)
{
    LoInvertCBranch(branch);
    SetCondition(branch, TupCCInverse[branch->condition]);
    if (branch->opcode > 0x5bb && branch->opcode < 0x71d)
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
    if (branch->opcode < 0x4f5 && branch->opcode > 0)
        LoCorrectCBranch(branch, TupCCReverse[branch->condition]);
    SetCondition(branch, TupCCReverse[branch->condition]);
}

// @ 0x10106390 forced 0,9,10,12,1,2,3,13,14,11~,4,5,6,7,8~
int Tuple::HasFallThrough(Tuple *t)
{
    if (t->kind == 0x11 && !t->defaultTarget && t->opcode != 0x54d) {
        unsigned op = t->opcode;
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
        old = item->defaultTarget;
        RemoveFromBranchList(old, item);
        item->defaultTarget = target;
    } else {
        old = item->target;
        RemoveFromBranchList(old, item);
        item->target = target;
    }
    AddToBranchList(target, item);
    if (replaceAll) {
        Tuple *p = item->kind == 0x13 ? item->cases : item->next;
        for (; p; p = p->next) {
            if (p->target == old) {
                RemoveFromBranchList(old, p);
                p->target = target;
                AddToBranchList(target, p);
            }
        }
    }
}
