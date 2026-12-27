// Lowering a switch whose cases are close together: a chain of subtractions and branches.
// @ 0x10155690 forced 0,1,2,3,4,18,10,11,12,13,14,15,16,19,20,24,25,23,17~,5,6,8/9,21,22,26,7; counts entry=1000 fill bi@21.0=0:0:0; speed off; reg t438 eax
#include "context.h"
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +4
    int opcode;
    int kindAndFlags;
    TupleType type;                 // +10
    int field_14, field_18, field_1c, field_20, field_24;
    struct ProbeInfo *probe;        // +28
    int field_2c;
    Tuple *src;                     // +30
    Tuple *dst;                     // +34
    int field_38;
    Tuple *defaultLabel;            // +3c
    struct casenode_st *cases;      // +40
    int field_44, field_48, field_4c;
    unsigned char switchFlags;      // +50, bit 2: no default

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert,
                             Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long op, unsigned char cond, Tuple *target, Tuple *flags, Tuple *compare,
                             Insert insert, Tuple *where);
    static void RemoveSwitch(Tuple *t);
};

struct ProbeInfo {
    char field_0[0x1c];
    __int64 *total;                 // +0x1c
};

struct casenode_st {
    casenode_st *next;              // +0
    casenode_st *prev;              // +4
    __int64 lo;                     // +8
    __int64 hi;                     // +10
    Tuple *target;                  // +18
    int field_1c;
    __int64 *count;                 // +20
};

extern TupleType g_103fa870;

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall LoLowerTuple(Tuple *);
struct tagPROBEINFO *__fastcall PogoSetSwitchBranchInfo(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *, __int64, __int64);

Tuple *__fastcall SwMdLowerSubSwitch(Tuple *t)
{
    int value = 0;
    __int64 total = 0;
    __int64 seen = 0;
    if (tlsContext.profileMode == 2)
        total = *t->probe->total;
    Tuple *tmp = LoMakeTmpVarReg(t->type);
    Tuple *last = Tuple::MakeUnary(0x13b, t->type, tmp, t->src, Tuple::InsertAfter, t);
    casenode_st *node = t->cases;
    while (node) {
        if (!node->prev && (t->switchFlags & 2))
            break;
        __int64 diff = (int)node->hi - value;
        if (diff == 1) {
            last = Tuple::MakeUnary(0x75, t->type, tmp, tmp, Tuple::InsertAfter, last);
            Tuple::AppendDst(last, Tuple::MakePhysReg(0x161, g_103fa870));
        // The halves one by one: `diff != 0` would `or` them together.
        } else if ((unsigned)diff != 0 || (unsigned)((unsigned __int64)diff >> 32) != 0) {
            last = Tuple::MakeBinary(0x29e, t->type, tmp, tmp, Tuple::MakeIntConst(t->type, diff),
                                     Tuple::InsertAfter, last);
            Tuple::AppendDst(last, Tuple::MakePhysReg(0x161, g_103fa870));
        }
        last = Tuple::MakeTmpCompare(0x53d, t->type, tmp, Tuple::MakeIntConst(t->type, 0), Tuple::InsertAfter, last);
        Tuple *branch = Tuple::MakeBranch(0x546, 1, node->target, last->dst, last, Tuple::InsertAfter, last);
        value = (int)node->hi;
        LoLowerTuple(branch);
        LoLowerTuple(last);
        if (tlsContext.profileMode) {
            if (tlsContext.profileMode == 1) {
                PogoSetSwitchBranchInfo(branch);
            } else {
                __int64 count = *node->count;
                seen += count;
                PogoAnnotateValueBranch(branch, count, total - seen);
            }
        }
        last = branch;
        node = node->prev;
    }
    Tuple *end;
    if (t->switchFlags & 2)
        end = Tuple::MakeBranch(0x547, 0, node->target, 0, 0, Tuple::InsertAfter, last);
    else
        end = Tuple::MakeBranch(0x547, 0, t->defaultLabel, 0, 0, Tuple::InsertAfter, last);
    LoLowerTuple(end);
    Tuple *next = t->next;
    Tuple::RemoveSwitch(t);
    return next;
}
