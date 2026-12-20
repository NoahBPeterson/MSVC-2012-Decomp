// Switch case target replacement.
#include "tuple.h"

// @ 0x10183b00 open 97% layout: same instructions; the original puts the kind==0x13 arm and the loop epilogue out of line (profile block order), ours is 2 bytes shorter
void __fastcall Tuple::ReplaceSwitchCaseTarget(Tuple *branch, Tuple *target, int index)
{
    Tuple *old;
    if (branch->kind != 0x13) {
        old = branch->prev;
        RemoveFromBranchList(old, branch);
        branch->prev = target;
    } else {
        old = (Tuple *)branch->field_3c;
        RemoveFromBranchList(old, branch);
        branch->field_3c = (int)target;
    }
    AddToBranchList(target, branch);
    if (index != 0 && branch->kind == 0x13) {
        Tuple *c = (Tuple *)branch->field_40;
        while (c) {
            if (c->prev == old) {
                RemoveFromBranchList(old, c);
                c->prev = target;
                AddToBranchList(target, c);
            }
            c = c->next;
        }
    }
}
