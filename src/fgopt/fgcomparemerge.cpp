// build: ltcg
// fgopt.obj: merging a compare and its branch with the same compare further on. Built at link time: the original
// knows which registers IsSttniCmp and Remove leave alone, and that Remove does not read its second argument.
#pragma pack(push, 1)
struct tagBLOCK;
struct tagSYM;

// The compiler's thread state: only what this file reads, named by its offset.
struct ThreadState {
    char pad_0[0x1073c];
    int field_1073c;               // 0x1073c: the profile mode
    char pad_10740[0x113f4 - 0x10740];
    char *field_113f4;             // 0x113f4
};
__declspec(thread) ThreadState tls_0;
extern const unsigned long TupCCChain[];

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    union { tagBLOCK *block; int field_1c; };                    // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    union { int field_28; tagSYM *reg; };                        // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    union { int field_3c; Tuple *condSetterList; };              // 0x3c
    int field_40;                  // 0x40
    int field_44;                  // 0x44
    unsigned short field_48;       // 0x48
    unsigned short field_4a;       // 0x4a
    int field_4c;                  // 0x4c
    int field_50;                  // 0x50
    int field_54;                  // 0x54

    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static void Remove(Tuple *t, int flags);
    static void Free(Tuple *t);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static int IsSttniCmp(Tuple *t);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static void RemoveBranch(Tuple *t);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
};

struct tagSYM {
    char pad_0[9];
    unsigned char field_9;        // 0x09
    char pad_a;                   // 0x0a
    unsigned char field_b;        // 0x0b
    void *field_c;                // 0x0c
    char pad_10[0x18 - 0x10];
    Tuple *def;                   // 0x18
    char pad_1c[4];
    int field_20;                 // 0x20
    int field_24;                 // 0x24
};

// A pointer kept unaligned at 0x37 of a symbol record.
struct UnalignedTuplePtr { char pad[0x37]; Tuple *ptr; };
#pragma pack(pop)

unsigned char FgMdInstrsMatch(Tuple *a, Tuple *b);
int ItfKilledInRange(Tuple *a, Tuple *b, Tuple *c);
Tuple *FgCompareMergeHelper(Tuple *a, Tuple *b, Tuple *c, int d, int e);
Tuple *FgFindCompare(Tuple *t, Tuple *(*fn)(Tuple *));
int FgAreSameCompare(Tuple *a, Tuple *b, Tuple *c, int d, int e);

__declspec(noinline) int Tuple::IsSttniCmp(Tuple *t)
{
    switch (t->opcode) {
    case 0x272: case 0x273: case 0x274: case 0x275:
    case 0x368: case 0x369: case 0x36e: case 0x36f:
        return 1;
    default:
        return 0;
    }
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsOtherBranch(unsigned op)
{
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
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

static __forceinline unsigned char ConditionOf(Tuple *t)
{
    return t->condition & 0x1f;
}

static __forceinline Tuple *TargetOf(Tuple *branch)
{
    Tuple *target = ((UnalignedTuplePtr *)branch->src->sym)->ptr;
    __assume(branch != 0);
    return target;
}

// @ 0x100b4910 forced 0,2,10,11,19,21,22,32,33,34,46,47,51,52,53,54,55,64,90,91,20,3,4,5,6,7,1,35,36,44,45~,65,66,67,75,76,77,78,79,87,89,48,49,50,88,80,81,82,84,85,86/8,9,12,13,14,15,16,17,18,23,24,25,26,27,28,29,30,31,37,38,39,40,41,42,43,56,57,58,59,60,61,62,63,68,69,70,71,72,73,74,83; reg _a$1#2 eax; reg t896 eax; frame align pad
int FgCompareMerge(Tuple *a, Tuple *b, Tuple **out)
{
    unsigned char changed = 0;
    unsigned char flag = 0;

    if (tls_0.field_1073c == 1)
        return 0;
    if (a->next != b) {
        for (Tuple *s = a->src; s; s = s->next) {
            if (ItfKilledInRange(a->next, b->prev, s))
                return 0;
        }
        if (Tuple::IsSttniCmp(a)) {
            Tuple *phys = Tuple::MakePhysReg(a->dst->reg->field_20, a->dst->type);
            if (ItfKilledInRange(a->next, b, phys))
                flag = 1;
        }
    }
    int same = 1;
    if (IsMergeableBranch(b)) {
        Tuple *s = TargetOf(b)->next;
        while (KindOf(s) == 0x16)
            s = s->next;
        if ((a->flags & 4) && (s->flags & 4)) {
            Tuple *p = a->prev;
            Tuple *n = s->next;
            if ((p->flags & 1) && (n->flags & 1) && (p->flags & 4) && (n->flags & 4) && p != s
                && FgMdInstrsMatch(p, s))
                s = n;
            else
                s = 0;
        }
        if (s && (s->flags & 1)) {
            if (!Tuple::FindSrcRegInterf(s, (tagSYM *)(tls_0.field_113f4 + 0x89e4)))
                same = 0;
            else if (IsMergeableBranch(s) && ConditionOf(s) != 2 && ConditionOf(s) != 1)
                same = 0;
        }
        Tuple *merged = FgCompareMergeHelper(a, b, s, 1, flag);
        if (merged) {
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(s);
            Tuple::ReplaceBranchTarget(b, label, 0);
            changed = 1;
            if (ConditionOf(merged) != 1 && ConditionOf(merged) != 2)
                same = 0;
        }
    }

    Tuple *s = FgFindCompare(b, Tuple::FindNextLabelOrInstr);
    if (s) {
        if (s->flags & 1)
            s = ItfKilledInRange(a->next, s->prev, s) ? 0 : s;
        if (s && (a->flags & 4) && (s->flags & 4)) {
            Tuple *p = a->prev;
            Tuple *q = s->prev;
            if ((p->flags & 1) && (q->flags & 1) && (p->flags & 4) && (q->flags & 4)) {
                if (!FgMdInstrsMatch(p, s))
                    return changed;
            } else {
                s = 0;
            }
        }
    }
    Tuple *r = FgCompareMergeHelper(a, b, s, 0, flag);
    if (r && (unsigned char)FgAreSameCompare(a, s, b, same, 1)) {
        changed = 1;
        if (IsMergeableBranch(b) && KindOf(r) == 0x11 && r->field_3c) {
            unsigned char cb = ConditionOf(b);
            unsigned char cr = ConditionOf(r);
            if (cb == cr || (TupCCChain[cr] & (1 << cb))) {
                Tuple::RemoveBranch(r);
            } else if (TupCCChain[cb] & (1 << cr)) {
                if (TargetOf(b) == TargetOf(r) && Tuple::FindNextLabelOrInstr(b) == s) {
                    if (tls_0.field_1073c == 2)
                        *(__int64 *)&r->reg->field_20 += *(__int64 *)&b->reg->field_20;
                    Tuple::RemoveBranch(b);
                }
            }
        }
        if (*out == s)
            *out = s->next;
        Tuple::Remove(s, 0);
    }
    return changed;
}

