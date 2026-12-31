// Emits the two compares and branches of one step of a switch's binary search.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
#include "accessors.h"
CHECKED_READ(mode)
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;
    __int64 high;
    Tuple *label;
    int field_1c;
    __int64 field_20;
    __int64 field_28;
    __int64 field_30;
    __int64 field_38;
};
struct tagFUNC;
struct tagPOGOMODE { int mode; };
tagSYMBOL *funcnewlabel(tagFUNC *func);
tagPROBEINFO *PogoSetSwitchBranchInfo(Tuple *branch);
void PogoAnnotateValueBranch(Tuple *branch, __int64 a, __int64 b);
// @ 0x10167360 forced 0,4,5,6,8,12,7/1,2,3,9,10,11; reg _compare$2 edx
Tuple *SwBinarySearch(casenode_st *node, Tuple **label, Tuple *value, Tuple *where)
{
    *label = Tuple::MakeLabel(funcnewlabel(tlsContext.tls_dcd0));
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, node->high), Tuple::InsertListAfter, where);
    Tuple *branch = Tuple::MakeBranch(0x546, 4, *label, compare->dst, compare, Tuple::InsertListAfter, compare);
    if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode))) {
        if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode)) == 1)
            PogoSetSwitchBranchInfo(branch);
        else
            PogoAnnotateValueBranch(branch, node->field_30, node->field_28 + node->field_20);
    }
    compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, node->low), Tuple::InsertListAfter, branch);
    branch = Tuple::MakeBranch(0x546, node->high == node->low ? 1 : 6, node->label, compare->dst, compare, Tuple::InsertListAfter, compare);
    int mode = ((tagPOGOMODE &)tlsContext.profileMode).mode;
    if (mode) {
        if (mode == 1)
            PogoSetSwitchBranchInfo(branch);
        else
            PogoAnnotateValueBranch(branch, node->field_28, node->field_20);
    }
    return branch;
}
