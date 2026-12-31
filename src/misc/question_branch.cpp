// build: ltcg /Ob1
#include "tuple.h"
struct QuestionInfo {
    Tuple *branch, *otherBranch, *keep, *field_c, *end;
};

// Both callees are visible so LTCG can discard the unused arguments.
int Tuple::TransferAnnotationsInRange(Tuple *p, Tuple *last, void (__fastcall *)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *stop = last->next;
    int moved = 0;
    while (p != stop) {
        Tuple *next = p->next;
        if (IsAnnotation(p)) {
            Unlink(p);
            InsertBefore(where, p);
            moved = 1;
        }
        p = next;
    }
    return moved;
}

void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10181760 forced 0,2,3,4,5,6,7,8,1; prio info last; prio next first; prio stop first; reg stop ebx; reg next edi; reg end edi; speed off
void MscQuestionRemoveBranch(QuestionInfo &info)
{
    Tuple *first = info.branch->next;
    Tuple *end = info.end;
    Tuple::TransferAnnotationsInRange(first, end->prev, Tuple::InsertBefore, info.branch);
    Tuple::RemoveBranch(info.branch);
    if (info.otherBranch)
        Tuple::RemoveBranch(info.otherBranch);
    Tuple *stop = end->next;
    Tuple *next;
    for (Tuple *p = first; p != stop; p = next) {
        next = p->next;
        if (p->kind != 0x19 && p->kind != 0x1a && p != info.keep)
            Tuple::Remove(p, 0);
    }
}
