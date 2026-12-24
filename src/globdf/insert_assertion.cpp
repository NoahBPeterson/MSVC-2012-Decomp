// build: ltcg /O2
// GdfInsertAssertion (globdf.obj): what a compare and the branch behind it say about their operands is written down as
// assertion tuples: one at the head of the block that the branch goes to, one at the head of the block that follows.
// The layouts are the field offsets read off c2.dll 17.00.61030; the tuple and hash steps that the original has in line
// are the library's (src/tuple, src/hash).

enum tagMEMPOOL { MEMPOOL_TUPLE = 0 };

struct tagBLOCK;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned base() const { return (bits >> 12) & 0x1f; }
    __forceinline bool isFloat() const { return (bits & 0x1f000) == 0x5000; }
    // 1 << base for one of the four integral bases, 0 for any other. integralMask() is the same as a value of its own,
    // which is what the original has at the head of GdfInsertAssertion.
    __forceinline int isIntegral() const { return (1 << base()) & 0x1e; }
    __forceinline int integralMask() const
    {
        int mask = (1 << base()) & 0x1e;
        if (!mask)
            return 0;
        return mask;
    }
};

enum { FLAG_INSTRUCTION = 1 };              // Tuple::flags: the tuple stands for an instruction

enum TupleKind {
    KIND_REGISTER = 1,
    KIND_SYMBOL = 2,
    KIND_CONST = 7,
    KIND_ADDRESS = 8,
    KIND_OPERATION = 0xc,
    KIND_BRANCH = 0x11,
    KIND_BLOCK = 0x19,
    KIND_LABEL = 0x1a
};

enum Opcode {
    OP_SYMBOL = 0x4fc,
    OP_NONE = 0x4f6,                        // no assertion can be made
    OP_COMPARE = 0x53d,
    OP_ASSERT_EQ = 0x53f,                   // the six assertions, in the order of the conditions 1 to 6
    OP_ASSERT_NE = 0x540,
    OP_ASSERT_3 = 0x541,
    OP_ASSERT_4 = 0x542,
    OP_ASSERT_5 = 0x543,
    OP_ASSERT_6 = 0x544,
    OP_SELECT = 0x552,
    OP_ASSUME = 0x58d                       // the value is known not to be zero
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *__fastcall operator new(unsigned size, tagMEMPOOL pool);
public:
    typedef void (__fastcall *Insert)(Tuple *where, Tuple *t);

    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d
    unsigned char field_e;
    unsigned char condition;                // 0x0f: of a branch; bit 5: false if an operand is a NaN
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    tagBLOCK *field_1c;
    unsigned short line;                    // 0x20

    __forceinline Tuple(unsigned char k) : kind(k) {}

    static Tuple *__fastcall UseLeaf(Tuple *leaf);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
    static Tuple *__fastcall MakeHshBinary(unsigned long op, TupleType type, Tuple *left, Tuple *right, Insert insert,
                                           Tuple *where);

    static Tuple *MakeSymInl(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeHshSymInl(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *MakeBinaryInl(unsigned long op, TupleType type, Tuple *dst, Tuple *left, Tuple *right, Insert insert,
                                Tuple *where);
    static Tuple *MakeHshBinaryInl(unsigned long op, TupleType type, Tuple *left, Tuple *right, Insert insert,
                                   Tuple *where);
};

class SymTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                            // 0x24
    int field_28;
    __forceinline SymTuple() : Tuple(KIND_SYMBOL) {}
};

class ConstTuple : public Tuple {
public:
    int field_24;
    __int64 value;                          // 0x28
};

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;                   // 0x47: 1: the label can be reached in other ways too
};
#pragma pack(pop)

class LabelTuple : public Tuple {
public:
    int field_24;
    tagBLOCK *block;                        // 0x28
    LabelInfo *info;                        // 0x2c
};

class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned char field_24;
    unsigned char useKind;                  // 0x25
    int field_28;
    int field_2c;
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
    int field_38;
    unsigned char selectCondition;          // 0x3c
    __forceinline OpTuple() : Tuple(KIND_OPERATION) {}
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    void *field_18;                         // 0x18
    char field_1c[8];
    int offset;                             // 0x24
    int size;                               // 0x28
    char field_2c[0xb];
    LabelTuple *label;                      // 0x37: of a label's symbol
};
#pragma pack(pop)

struct tagFUNC {
    char field_0[0x48];
    int firstLine;                          // 0x48
};

struct tagFLOWEDGE {
    tagFLOWEDGE *nextSucc;                  // 0x00
    tagFLOWEDGE *nextPred;                  // 0x04
};

struct tagBLOCK {
    tagBLOCK *next;                         // 0x00
    tagBLOCK *prev;                         // 0x04
    tagFLOWEDGE *preds;                     // 0x08
    tagFLOWEDGE *succs;                     // 0x0c
    char field_10[0xc];
    Tuple *first;                           // 0x1c
};

struct ThreadState {
    char field_0[0xdcb0];
    unsigned sourceLine;                    // 0xdcb0
    char field_dcb4[8];
    unsigned line;                          // 0xdcbc: the line that new tuples get
    char field_dcc0[0x13000 - 0xdcc0];
};
__declspec(thread) ThreadState tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

extern const unsigned char TupCCInverse[];     // the opposite of each condition; every entry is below 32
static __forceinline unsigned char InverseOf(unsigned char condition)
{
    unsigned char inverse = TupCCInverse[condition];
    __assume(inverse < 32);
    return inverse;
}

unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall HshEnterAssertion(unsigned long op, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long op, TupleType type);
void __cdecl HshMakeSrcList(unsigned count, ...);
void __fastcall HshUpdateKillLists(tagSYM *sym);

// The __assume (nobody asks these about a null tuple) makes c2 read the field again at each use, as the original does.
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
static __forceinline Tuple *NextTuple(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline tagSYM *SymOf(Tuple *t) { return ((SymTuple *)t)->sym; }
static __forceinline Tuple *SrcOf(Tuple *t) { return ((OpTuple *)t)->src; }
static __forceinline Tuple *DstOf(Tuple *t) { return ((OpTuple *)t)->dst; }

Tuple *__fastcall FindSrc(Tuple *t, tagSYM *sym);
int __fastcall SharesStorage(tagSYM *a, tagSYM *b);

// ---- the callees' bodies, which the link-time build of the original knew ----

// The first use of sym behind t; *use is its operand.
__declspec(noinline) Tuple *__fastcall Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **use)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & FLAG_INSTRUCTION) {
            Tuple *leaf = FindSrc(t, sym);
            if (leaf) {
                if (use)
                    *use = leaf;
                return t;
            }
        } else if ((1 << t->kind) & (1 << KIND_REGISTER | 1 << KIND_SYMBOL) && SharesStorage(SymOf(t), sym)) {
            if (use)
                *use = t;
            return 0;
        }
    }
    return 0;
}

__declspec(noinline) Tuple *__fastcall Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    t = t->prev;
    while (t && t->kind != kind)
        t = t->prev;
    return t;
}

// A second kind to look for keeps the link from giving the search only KIND_BLOCK.
Tuple *__fastcall FindLabelBefore(Tuple *t)
{
    return Tuple::FindPrev(t, KIND_LABEL);
}

// The assertion for a condition from 1 to 6.
static __forceinline unsigned long AssertionOpcode(unsigned char condition)
{
    switch (condition) {
        case 5: return OP_ASSERT_5;
        case 4: return OP_ASSERT_4;
        case 3: return OP_ASSERT_3;
        case 2: return OP_ASSERT_NE;
        case 1: return OP_ASSERT_EQ;
        default: return OP_ASSERT_6;
    }
}

unsigned long __fastcall HshGetAssertionOpcode(unsigned char condition);
unsigned long __fastcall GdfGetNaNSafeFloatAssertion(unsigned long opcode, int nanSafe);

// ---- in line in the original ----

__forceinline Tuple *Tuple::MakeSymInl(unsigned long op, TupleType type, tagSYM *sym)
{
    SymTuple *t = new (MEMPOOL_TUPLE) SymTuple;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->sym = sym;
    return t;
}

__forceinline Tuple *Tuple::MakeHshSymInl(unsigned long op, TupleType type, Tuple *a, Tuple *b)
{
    tagSYM *sym;
    if (op >= OP_ASSERT_EQ && op <= OP_ASSERT_6) {
        sym = HshEnterAssertion(op, type, a, b);
    } else {
        HshMakeSrcList(2, a, b);
        sym = HshEnterLocal(op, type);
    }
    return MakeSymInl(OP_SYMBOL, type, sym);
}

__forceinline Tuple *Tuple::MakeBinaryInl(unsigned long op, TupleType type, Tuple *dst, Tuple *left, Tuple *right,
                                          Insert insert, Tuple *where)
{
    OpTuple *t = new (MEMPOOL_TUPLE) OpTuple;
    t->flags |= FLAG_INSTRUCTION;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = UseLeaf(dst);
    t->src = UseLeaf(left);
    t->src->next = UseLeaf(right);
    AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = (unsigned short)tls_0.line;
    return t;
}

__forceinline Tuple *Tuple::MakeHshBinaryInl(unsigned long op, TupleType type, Tuple *left, Tuple *right, Insert insert,
                                             Tuple *where)
{
    Tuple *dst = MakeHshSymInl(op, type, left, right);
    HshUpdateKillLists(SymOf(dst));
    return MakeBinaryInl(op, type, dst, left, right, insert, where);
}

static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << KindOf(t)) & (1 << KIND_REGISTER | 1 << KIND_SYMBOL);
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsConstOrAddress(Tuple *t)
{
    int mask = (1 << KindOf(t)) & (1 << KIND_CONST | 1 << KIND_ADDRESS);
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsNonzero(Tuple *t)                // of a constant
{
    return ((ConstTuple *)t)->value != 0;
}

// The next instruction of the block, or 0.
static __forceinline Tuple *InstructionInBlock(Tuple *t)
{
    for (; t; t = t->next) {
        if (t->flags & FLAG_INSTRUCTION)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// The same, but a label ends the search as well.
static __forceinline Tuple *InstructionOrLabel(Tuple *t)
{
    for (; t; t = t->next) {
        if (t->flags & FLAG_INSTRUCTION)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
        if (t->kind == KIND_LABEL)
            return t;
    }
    return 0;
}

static __forceinline int IsShared(LabelInfo *info)
{
    int shared = info->flags & 1;
    if (!shared)
        return 0;
    return shared;
}

static __forceinline bool IsSharedLabel(Tuple *t)
{
    return KindOf(t) == KIND_LABEL && IsShared(((LabelTuple *)t)->info);
}

// The line of t becomes the current one: relative to the function for new tuples, absolute for messages.
static __forceinline void SetCurrentLine(unsigned short line)
{
    State()->line = line;
}
static __forceinline unsigned short LineOf(Tuple *t) { return t->line; }
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    SetCurrentLine(t->line);
    if (LineOf(t))
        State()->sourceLine = LineOf(t) + func->firstLine;
}
static __forceinline void AssertAfter(Tuple *where, unsigned long op, TupleType type, Tuple *left, Tuple *right)
{
    ((OpTuple *)Tuple::MakeHshBinary(op, type, left, right, Tuple::InsertAfter, where))->useKind = 2;
}

// @ 0x100bf0f0 forced 0,29,30,31,32,34,35,36,40,37,42,43,44,46,47,48,49,50,51,55,56,59,61,62,68,69,77,79,80,82,84,85,86,93,89,95,96,97,98,99,101,102,104,105,107,108,109,110,70,76,63,65,67,54,78,33~,71,72,73,90,94,66,53,45~,83,52,74,75,57,58,81~,1,2,3,4,5,6,7,8,9,11,12,13,14,16,17,18,19,21,23,24,22,91,92,15,41,103,106/10,25,26,27,28,20,38,39,60,64,87,88,100; speed off; reg t1794 esi; reg _second$1 esi; reg t1766 edx; frame align pad
void __fastcall GdfInsertAssertion(tagFUNC *func, Tuple *t, tagBLOCK *block)
{
    if (t->opcode == OP_ASSUME) {
        Tuple *select = t->prev;
        if (!t->type.integralMask())
            return;
        // A select between zero and another constant, by a compare: then the compare itself is what is known.
        Tuple *compare;
        if (IsRegOrSym(SrcOf(t)) && select && select->opcode == OP_SELECT && (compare = select->prev) != 0
            && compare->opcode == OP_COMPARE && !Tuple::CmpLeafs(SrcOf(t), DstOf(select))
            && !Tuple::CmpLeafs(SrcOf(select), DstOf(compare))) {
            Tuple *left = SrcOf(compare);
            Tuple *right = left->next;
            if (!(KindOf(left) == KIND_CONST && KindOf(right) == KIND_CONST)) {
                // first and the two values that follow it: both constants, one of them zero.
                Tuple *first = SrcOf(select);
                if (KindOf(NextTuple(SrcOf(select))) == KIND_CONST
                    && KindOf(NextTuple(first->next)) == KIND_CONST
                    && IsNonzero(NextTuple(SrcOf(select))) != IsNonzero(NextTuple(first->next))) {
                    unsigned char condition = ((OpTuple *)select)->selectCondition;
                    if (!IsNonzero(NextTuple(SrcOf(select))))
                        condition = InverseOf(condition);
                    unsigned long op = HshGetAssertionOpcode(condition);
                    SetLine(func, t);
                    AssertAfter(t, op, compare->type, left, right);
                    return;
                }
            }
        }
        Tuple *value = SrcOf(t);
        TupleType type = value->type;
        if (type.isIntegral()) {
            Tuple *zero = Tuple::MakeIntConst(type, 0);
            SetLine(func, t);
            AssertAfter(t, OP_ASSERT_NE, type, value, zero);
        }
        return;
    }

    if (!block->succs)
        return;
    Tuple *first = SrcOf(t);
    if (IsRegOrSym(first) && SymOf(first)->field_18)
        return;
    Tuple *second = first->next;
    if (IsRegOrSym(second) && SymOf(second)->field_18)
        return;

    Tuple *use;
    Tuple *branch = Tuple::FindUseSym(t, SymOf(DstOf(t)), &use);
    if (!branch || branch->kind != KIND_BRANCH)
        return;
    if (InstructionInBlock(t->next) != branch || !block->succs->nextSucc)
        return;
    Tuple *left = SrcOf(t);
    Tuple *right = SrcOf(t)->next;
    if (IsConstOrAddress(left) && IsConstOrAddress(right))
        return;

    // Each assertion holds only where no other way leads into the block.
    unsigned char condition = branch->condition;
    unsigned char relation = condition & 0x1f;
    unsigned long op = AssertionOpcode(relation);
    if (!t->type.isFloat()
        || (op = GdfGetNaNSafeFloatAssertion(op, (condition >> 5) & 1)) != OP_NONE) {
        LabelTuple *label = SymOf(SrcOf(branch))->label;
        tagBLOCK *target = label->block;
        if (!target)
            target = ((LabelTuple *)Tuple::FindPrev(label, KIND_BLOCK))->block;
        if (target->preds && !target->preds->nextPred 
            && !(label->next->kind == KIND_LABEL && IsShared(((LabelTuple *)label->next)->info))) {
            SetLine(func, label);
            AssertAfter(label, op, t->type, left, right);
        }
    }

    op = AssertionOpcode(InverseOf(relation));
    if (t->type.isFloat()) {
        unsigned char opposite = ~branch->condition;    // the other way round for a NaN too
        op = GdfGetNaNSafeFloatAssertion(op, (opposite >> 5) & 1);
        if (op == OP_NONE)
            return;
    }
    Tuple *where = block->next->first;
    if (KindOf(where->next) == KIND_LABEL)
        where = where->next;
    if (!block->next->preds || block->next->preds->nextPred)
        return;
    if (IsSharedLabel(where->next))
        return;
    Tuple *follower = InstructionOrLabel(where->next);
    if (follower)
        SetLine(func, follower);
    ((OpTuple *)Tuple::MakeHshBinaryInl(op, t->type, left, right, Tuple::InsertAfter, where))->useKind = 2;
}
