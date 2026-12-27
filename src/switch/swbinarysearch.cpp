// Emits the two compares and branches of one step of a switch's binary search.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    Tuple *field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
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
