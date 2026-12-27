// build: /Ob1
// Takes a branch out of the list of branches that a label keeps.
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char labelKind;
    char field_36;
    Tuple *label;
    unsigned field_3b;
    int branchCount;
};
#pragma pack(pop)

// Branch-list entries use the type and field_14 slots for the branch and
// the tail pointer. Only the head carries the tail.
struct BranchRef {
    void *vtable;
    BranchRef *next;
    char field_8[8];
    Tuple *branch;
    BranchRef *tail;
};

// @ 0x10048b10 forced 0,3,4,7,1,2,5,6; counts entry=1000 fill bi@9.0=0:0:0; speed off
void Tuple::RemoveFromBranchList(Tuple *label, Tuple *branch)
{
    BranchRef *ref = (BranchRef *)label->src;
    BranchRef *removed;
    if (ref->branch == branch) {
        removed = ref;
        BranchRef *next = ref->next;
        label->src = (Tuple *)next;
        if (next)
            next->tail = ref->tail;
    } else {
        while (ref->next->branch != branch)
            ref = ref->next;
        removed = ref->next;
        ref->next = removed->next;
        BranchRef *head = (BranchRef *)label->src;
        if (removed == head->tail)
            head->tail = ref;
    }
    Free((Tuple *)removed);
    --((tagSYMBOL *)label->field_2c)->branchCount;
}
