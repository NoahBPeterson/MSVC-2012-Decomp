#include <string.h>
#include <new>
#include "context.h"
#pragma intrinsic(memset)

enum tagMEMPOOL { MP_HEAP = 0 };
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static Tuple *CopyCondSetterList(Tuple *);
};
class BranchListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *branch;
    BranchListTuple *tail;
    unsigned field_18;
    BranchListTuple() : Tuple(0x1c) { field_e |= 1; }
};
class CondSetterListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *setter;
    CondSetterListTuple() : Tuple(0x1e) {}
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3f];
    int branchCount;
};
#pragma pack(pop)
class LabelTuple : public Tuple {
public:
    char field_10[0x1c];
    tagSYMBOL *symbol;
    BranchListTuple *branches;
};
class BranchTuple : public Tuple {
public:
    char field_10[0x2c];
    CondSetterListTuple *setters;
};
char *getmem(unsigned, unsigned);

// @ 0x10048b60 forced 0,1,3,4,6,5,2; frame align pad
Tuple *Tuple::AddToBranchList(Tuple *target, Tuple *branch)
{
    LabelTuple *label = (LabelTuple *)target;
    void *storage = tlsContext.freeTuples[0x1c];
    if (storage) {
        tlsContext.freeTuples[0x1c] = tlsContext.freeTuples[0x1c]->next;
        memset(storage, 0, sizeof(BranchListTuple));
    } else {
        storage = getmem(MP_HEAP, sizeof(BranchListTuple));
    }
    __assume(storage != 0);
    BranchListTuple *node = ::new (storage) BranchListTuple;
    node->branch = branch;
    if (label->branches)
        label->branches->tail->next = node;
    else
        label->branches = node;
    label->branches->tail = node;
    ++label->symbol->branchCount;
    return node;
}

// @ 0x1019dcd0 forced 0,2,3,5,10,11,12,1,4/6,7,8,9; frame align pad
Tuple *Tuple::CopyCondSetterList(Tuple *branch)
{
    CondSetterListTuple *src = ((BranchTuple *)branch)->setters;
    if (!src)
        return 0;
    CondSetterListTuple *head = new (MP_HEAP) CondSetterListTuple;
    head->setter = src->setter;
    CondSetterListTuple *tail = head;
    while ((src = (CondSetterListTuple *)src->next) != 0) {
        CondSetterListTuple *node = new (MP_HEAP) CondSetterListTuple;
        node->setter = src->setter;
        tail->next = node;
        tail = node;
    }
    tail->next = 0;
    return head;
}
