#include "../tuple/operand_lists.h"
// The record BuildQuestion fills in: only the words this function reads.
struct QuestionInfo {
    Tuple *branch;
    Tuple *elseBranch;
    Tuple *keep;
    int field_c;
    Tuple *block;
};
// @ 0x10181760 open 100% regalloc: original keeps info in ebx then spills it to [ebp-4] and keeps next in edi; ours spills next; Remove called with no edx set
void __fastcall MscQuestionRemoveBranch(QuestionInfo &info)
{
    Tuple *branch = info.branch;
    Tuple *block = info.block;
    Tuple *p = branch->next;
    Tuple::TransferAnnotationsInRange(p, block->prev, (Tuple::InsertFn)&info, branch);  // the callee ignores the function; the original passes ecx
    Tuple::RemoveBranch(info.branch);
    if (!info.elseBranch) {
        Tuple *end = block->next;
        while (p != end) {
            Tuple *next = p->next;
            if (p->kind != 0x19 && p->kind != 0x1a && p != info.keep)
                Tuple::Remove(p, 0);
            p = next;
        }
    } else {
        Tuple::RemoveBranch(info.elseBranch);
    }
}
