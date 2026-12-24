// Zero-trip test inserted before a vectorised loop: the branch around the loop when it runs no times.
#include "accessors.h"
CHECKED_READ(info)

struct tagSYMBOL;
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    class Tuple *def;                                   // 0x18
    char field_1c[0x37 - 0x1c];
    Tuple *label;                                       // 0x37: the label a label symbol stands for
};
#pragma pack(pop)

struct DoLoopInfo;

enum { KIND_BRANCH = 0x11, KIND_LABEL = 0x1a };

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    char field_d[3];
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *ud_link;                                     // 0x18
    unsigned operandFlags;                              // 0x1c
    char field_20[4];
    tagSYM *sym;                                        // 0x24
    int region;                                         // 0x28
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    union { DoLoopInfo *info; int field_3c; };          // 0x3c

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
};

// The record behind the loop tuple's field_3c.
struct DoLoopInfo {
    char field_0[4];
    Tuple *upperBound;                                  // 0x04
    char field_8[0x31];
    unsigned char condition;                            // 0x39
    char field_3a[2];
    TupleType compareType;                              // 0x3c
    TupleType boundType;                                // 0x40
    char field_44[0x34];
    Tuple *debugTags;                                   // 0x78
    char field_7c[0x3c];
    int region;                                         // 0xb8
};

struct ThreadState {
    char field_0[0x10734];
    int field_10734;
};
extern __declspec(thread) ThreadState tls_8;
extern const unsigned char TupCCInverse[];

Tuple *VNF_ConvertSrc(Tuple *, TupleType, Tuple *);
void VNF_CopyDebugTagsAndRegion(Tuple *, Tuple *);
tagSYMBOL *newlabel();

static __forceinline bool HasLabel(unsigned long op)
{
    if (op == 0x54d) return false;
    if (op <= 0x5bb) return true;
    if (op >= 0x71d) return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int CurrentPhase()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->field_10734;
}

// @ 0x10163c40 forced 0,12,14,16,1,2,3,4,10/5,6,7,8,9,11,13,15
void VNF_InsertZeroTripTest(Tuple *loop, Tuple *end, Tuple *lower, Tuple *upper, Tuple *result, Tuple *where)
{
    Tuple *target = end->next;
    if (target->kind != KIND_LABEL) {
        if (target->kind == KIND_BRANCH && target->field_3c == 0 && HasLabel(target->opcode))
            target = target->src->sym->label;
        else {
            target = Tuple::MakeLabel(newlabel());
            target->region = end->region;
            Tuple::InsertAfter(end, target);
        }
    }
    Tuple *left = VNF_ConvertSrc(Tuple::Copy(lower, MEMPOOL_0), Read_info(loop)->boundType, where);
    if (!upper)
        upper = Tuple::Copy(Read_info(loop)->upperBound, MEMPOOL_0);
    Tuple *right = VNF_ConvertSrc(upper, Read_info(loop)->boundType, where);
    Tuple *compare = Tuple::MakeBinary(0x53d, Read_info(loop)->compareType, result, left, right, Tuple::InsertBefore, where);
    result->sym->def = compare;
    VNF_CopyDebugTagsAndRegion(compare, Read_info(loop)->debugTags);
    compare->dst->ud_link = compare;
    Tuple *branch = Tuple::MakeBranch(0x546, TupCCInverse[Read_info(loop)->condition], target, compare->dst, compare,
                                      Tuple::InsertBefore, where);
    branch->src->next->operandFlags |= 0x4000;
    VNF_CopyDebugTagsAndRegion(branch, Read_info(loop)->debugTags);
    if (CurrentPhase() == 2)
        branch->region = Read_info(loop)->region;
}
