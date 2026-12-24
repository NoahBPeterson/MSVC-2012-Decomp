// Merging two equal comparisons in the flow graph.
struct tagSYM;
class Tuple;
#pragma pack(push, 1)
// The record a branch target operand names: the label stands unaligned at 0x37.
struct BranchTarget { char pad[0x37]; Tuple *label; };
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char pad_0[0x20];
    int number;                    // 0x20
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char isInstr : 1;     // 0x0d
    unsigned char flag1 : 1;
    unsigned char lockStep : 1;    // the compare belongs together with the one before it
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    int field_1c;                  // 0x1c
    int field_20;                  // 0x20
    BranchTarget *target;          // 0x24
    tagSYM *reg;                   // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c: set on a branch that tests a condition

    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int IsSttniCmp(Tuple *t);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static void Free(Tuple *t);
};

extern const __int64 Opcode_dope[];
extern TupleType g_103e7364;
int FgAreSameCompare(Tuple *a, Tuple *b, Tuple *c, int d, int e);
int ItfKilledInRange(Tuple *first, Tuple *last, Tuple *leaf);
unsigned char FgCanRemoveLabel(Tuple *t);

static __forceinline int EndsBlock(unsigned char kind)
{
    int mask = (1 << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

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

static __forceinline tagSYM *DstReg(Tuple *t)
{
    Tuple *dst = t->dst;
    __assume(t != 0);
    return dst->reg;
}

static __forceinline bool SetsCondition(unsigned op)
{
    return op != 0 && op < 0x4f5 && (Opcode_dope[op] & 0x80000000) != 0;
}

// Whether the instruction may stand between the compare and its reader.
static __forceinline bool IsNeutral(Tuple *t, Tuple *compare)
{
    return t->isInstr && KindOf(t) != 0xf && !EndsBlock(KindOf(t)) &&
           !Tuple::FindSrcRegInterf(t, DstReg(compare)) && !Tuple::FindDstRegInterf(t, DstReg(compare));
}

// @ 0x100b4bb0 forced 0,1,2,3,61,62,4,5,6,7,8,16,17,18,20,21,22,29,37,38,51,52,53,55,60,30,31,32,33,34,56,54,19,39/9,10,11,12,13,14,15,23,24,25,26,27,28,35,36,40,41,42,43,44,45,46,47,48,49,50,57,58,59; frame align pad; reg t665 eax; reg t667 eax; reg _dst$1#2 edx; reg _dst$1#4 edx; order 21 5 < 2
Tuple *FgCompareMergeHelper(Tuple *a, Tuple *b, Tuple *c, int taken, int flag)
{
    if (!c || !SetsCondition(c->opcode))
        return 0;
    if (a == c || !FgAreSameCompare(a, c, b, taken, 0))
        return 0;
    unsigned char lockStep = a->lockStep;
    if (lockStep != c->lockStep)
        return 0;

    Tuple *start;
    if (IsMergeableBranch(b) && taken)
        start = TargetOf(b);
    else
        start = b;
    while (KindOf(start->next) == 0x16)
        start = start->next;
    // The original stores start into taken's stack slot here, once, and loads it again after the walk over a's operands,
    // which takes its register, so the walk uses the same variable. No plain copy survives c2's register allocator, so this one is volatile.
    (Tuple *volatile &)taken = start;

    Tuple *first;
    if (!lockStep) {
        first = c;
    } else {
        first = c->prev;
        a = a->prev;
        if (first->lockStep != a->lockStep)
            return 0;
        start = a->src;
        if (start) {
            do {
                if (ItfKilledInRange(a, b, start))
                    return 0;
                start = start->next;
            } while (start);
        }
        start = (Tuple *volatile &)taken;
    }
    if (first != start->next) {
        Tuple *leaf = c->src;
        if (leaf) {
            Tuple *end = first->prev;
            for (; leaf; leaf = leaf->next)
                if (ItfKilledInRange(start->next, end, leaf))
                    return 0;
        }
        if (Tuple::IsSttniCmp(c)) {
            Tuple *result = Tuple::MakePhysReg(c->dst->reg->number, c->dst->type);
            if (ItfKilledInRange(start->next, first->prev, result))
                flag = 1;
        }
    }
    if (flag) {
        Tuple *t = c;
        do {
            t = Tuple::FindNextLabelOrInstr(t);
            if (!t)
                return 0;
        } while (IsNeutral(t, c) || (KindOf(t) == 0x1a && FgCanRemoveLabel(t)));
        if (!t->isInstr || !Tuple::FindDstRegInterf(t, DstReg(c)) || Tuple::FindSrcRegInterf(t, DstReg(c)))
            return 0;
    }

    Tuple *reader = Tuple::FindNextLabelOrInstr(c);
    Tuple *flags;
    if (KindOf(reader) == 0x11 && reader->field_3c)
        flags = reader->src->next;
    else
        flags = Tuple::MakePhysReg(0x161, g_103e7364);
    Tuple *last = first->prev;
    if (start != last && ItfKilledInRange(start, last, flags)) {
        if (!(KindOf(reader) == 0x11 && reader->field_3c))
            Tuple::Free(flags);
        return 0;
    }
    return reader;
}
