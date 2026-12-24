// Recognize broadcast sources during SSA store combining.

struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *base;                                // 0x0c: the full register
    char field_10[0x10];
    unsigned number;                             // 0x20
    char field_24[0x40];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned opcode;                             // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    unsigned type;                               // 0x10
    unsigned field_14;
    Tuple *def;                                  // 0x18
    char field_1c[0xc];
    union {
        __int64 value;                           // 0x28: of an integer constant
        tagSYM *reg;
    };
    Tuple *src;                                  // 0x30
};

extern __declspec(thread) tagSYM *tls_113f4;     // the physical registers
extern const unsigned long RegAttrib[];
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);

enum { REG_XMM0 = 144 };

// Accessors: the original reads the member again at each use (docs/codegen.md, "Reading fields").
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

// The value of an integer constant.
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

// Whether a leaf is a physical register.
static __forceinline bool IsReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDef(Tuple *t)
{
    if (!LeafKind(t) && !MemRefKind(t))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

// Whether both operands are the same known definition. The original asks for the first one's twice.
static __forceinline bool SameDefinition(Tuple *a)
{
    if (a->kind != 1 || KindOf(NextOf(a)) != 1)
        return false;
    if (!HasDef(a))
        return false;
    _ReadWriteBarrier();
    if (!HasDef(a))
        return false;
    if (a->def != NextOf(a)->def)
        return false;
    return true;
}

static __forceinline unsigned XmmIndex(tagSYM *xmm)
{
    _ReadWriteBarrier();
    return xmm->base->number - tls_113f4[REG_XMM0].base->number;
}

static __forceinline bool SameXmm(Tuple *a)
{
    if (a->kind != 1 || KindOf(NextOf(a)) != 1)
        return false;
    tagSYM *left = MscGetCorrespondingXMMRegister(a->reg, 0);
    tagSYM *right = MscGetCorrespondingXMMRegister(NextOf(a)->reg, 0);
    unsigned index = XmmIndex(right);
    if (XmmIndex(left) != index)
        return false;
    return true;
}

// @ 0x10171fd0 open 89% regalloc: left are the block order, the shifts of the two kind tests (merged here, two shifts in the original), the zero in a register for `def == 0`, and the thread block, which the original computes between the two MscGetCorrespondingXMMRegister calls; tried: pointers to the thread state, volatile, assumes, forcing CSE choices off one by one
int PpSsaIsBroadcast(Tuple *t, int width)
{
    switch (width) {
    case 2: case 4: case 8: {
        if (t->opcode != 0x2b5)
            return 0;
        if (((unsigned short)t->type & 0xfff) < 4)
            return 0;
        Tuple *a = t->src;
        if (a->kind != 1 || a->next->kind != 1)
            return 0;
        if (a->reg->number != a->next->reg->number)
            return 0;
        _ReadWriteBarrier();                     // keeps the compare a branch
        return 1;
    }
    case 16:
        switch (t->opcode) {
        case 0x13f: case 0x329:
            return 1;
        case 0x1ff: case 0x2b6: case 0x2b7:
            if (SameXmm(t->src))
                return 1;
            break;
        case 0x28c: case 0x3d5: {
            Tuple *a = t->src;
            unsigned __int64 selector = ValueOf(NextOf(NextOf(a))) & 3;
            if (SameDefinition(a) && (selector == 0 || selector == 3))
                return 1;
            break;
        }
        case 0x28d: case 0x3d6: {
            Tuple *a = t->src;
            unsigned __int64 selector = ValueOf(NextOf(NextOf(a))) & 0xff;
            if (SameDefinition(a) && (selector == 0 || selector == 0x55 ||
                                      selector == 0xaa || selector == 0xff))
                return 1;
            break;
        }
        case 0x2a8: case 0x2aa: case 0x3e4: case 0x3e6:
            if (SameDefinition(t->src))
                return 1;
            break;
        }
        break;
    }

    switch (t->opcode) {
    case 0x2eb: case 0x2ec:
        return 1;
    case 0x315: {
        Tuple *a = t->src;
        if (!SameXmm(a))
            return 0;
        Tuple *second = NextOf(a);
        if (KindOf(NextOf(second)) != 7)
            return 0;
        if (NextOf(second)->value != 1)
            return 0;
        return 1;
    }
    case 0x3cc: case 0x3e8: case 0x3e9: {
        Tuple *a = t->src;
        if (a->kind != 1)
            return 0;
        Tuple *b = a->next;
        if (b->kind != 1)
            return 0;
        unsigned first = tls_113f4[REG_XMM0].base->number;
        unsigned left = MscGetCorrespondingXMMRegister(a->reg, 0)->base->number - first;
        unsigned right = MscGetCorrespondingXMMRegister(b->reg, 0)->base->number - first;
        if (left != right)
            return 0;
        _ReadWriteBarrier();                     // keeps the compare a branch
        return 1;
    }
    }
    return 0;
}
