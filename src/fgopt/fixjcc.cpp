// Fixing conditional branches whose target is another conditional branch.
class Tuple;
#pragma pack(push, 1)
// The record a branch target operand names: the label stands unaligned at 0x37.
struct BranchTarget { char pad[0x37]; Tuple *label; };
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    char pad_10[0x24 - 0x10];
    BranchTarget *target;          // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c: set on a branch that tests a condition

    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static int HasBranchLabel(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
};

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_1073c;       // the profile mode
extern __declspec(thread) Tuple *tls_dc68;     // the label of the last branch changed here, and that branch
extern __declspec(thread) Tuple *tls_dc64;
extern const unsigned long TupCCChain[];
extern const unsigned long TupCCExclude[];
void PogoFgFixJccToJcc(Tuple *branch, Tuple *target, int flag);

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsOtherBranch(unsigned op)
{
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

static __forceinline Tuple *TargetOf(Tuple *branch)
{
    return branch->src->target->label;
}

static __forceinline Tuple *NextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)
            return t;
    }
    return 0;
}

static __forceinline int ProfileMode()
{
    int *mode = &tls_1073c;
    __assume(mode != 0);
    return *mode;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool IsMergeableBranch(Tuple *t)
{
    return KindOf(t) == 0x11 && (t->field_3c || !IsOtherBranch(t->opcode));
}

static __forceinline bool IsConditional(Tuple *t)
{
    return KindOf(t) == 0x11 && t->field_3c;
}

// @ 0x100b4240 forced 0,1,2,5,3,7,8,41,42,4,9,10,11,15,16,17,25,33,34,35,37,39,40,26,27,28,29,30,31,12,14,18,19,36~,6,13,32/20,21,22,23,24,38
int FgFixJccToJcc(Tuple *t)
{
    if (tls_123f4 || ProfileMode() == 1)
        return 0;
    Tuple *p = NextInstr(TargetOf(t));
    if (!p || p->kind != 0x11 || !p->field_3c || t == p)
        return 0;

    unsigned char cc = t->condition;
    if (TupCCExclude[cc & 0x1f] & (1 << (p->condition & 0x1f))) {
        if (ProfileMode() == 2)
            PogoFgFixJccToJcc(t, p, 0);
        Tuple *target = Tuple::FindOrMakeAnAdjacentLabel(p);
        Tuple::ReplaceBranchTarget(t, target, 0);
    } else {
        Tuple *label = 0;
        cc &= 0x1f;
        int count = 4;
        do {
            if (!IsMergeableBranch(p))
                break;
            if (!(TupCCChain[cc] & (1 << (p->condition & 0x1f))))
                break;
            if (!IsConditional(p) || t == p)
                break;
            if (!Tuple::HasBranchLabel(p)) {
                label = p->src;
                break;
            }
            label = TargetOf(p);
            p = Tuple::FindNextInstr(label);
        } while (--count);
        if (!label)
            return 0;
        if (label == tls_dc68 && t == tls_dc64)
            return 0;
        if (ProfileMode() == 2)
            PogoFgFixJccToJcc(t, label, 1);
        Tuple::ReplaceBranchTarget(t, label, 0);
        tls_dc68 = label;
        tls_dc64 = t;
        if (count <= 0)
            return 0;
    }
    return 1;
}
