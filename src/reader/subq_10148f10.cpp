// build: /O2
// RdrBinaryOp (reader.obj): makes the tuple of a binary or a compare operator from the two values on top of the
// reader's stack, after bringing them to one type and dropping an operation with a neutral constant.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void assert(const unsigned short *file, int line);

enum FPMOperation { FPM_OP_1C = 0x1c, FPM_OP_24 = 0x24 };
enum {
    OP_REG = 0x4fb,
    OP_ADD = 0x52c, OP_SUB, OP_MUL, OP_52F, OP_SHL, OP_AND, OP_OR, OP_XOR, OP_DIV,
    OP_SHR = 0x537, OP_COMPARE = 0x53d, OP_53F = 0x53f, OP_540
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType() {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;
struct tagSYM {
    TupleType type;                                     // 0x00
    void *symbol;
    unsigned char storage;                              // 0x08
    unsigned char field_9, flags, field_b;
    tagSYM *base;                                       // 0x0c
    char field_10[8];
    Tuple *definition;                                  // 0x18
    char field_1c[8];
    unsigned size;                                      // 0x24
    long offset;                                        // 0x28
    char field_2c[4];
    unsigned char alignment;                            // 0x30
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;                                  // 0x364
    char field_365[0x23];
    unsigned char flags_388;                            // 0x388
};

#pragma pack(push, 4)                                   // the constant at 0x28 does not align the tuple to 8
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void(__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;                                     // 0x10
    char field_14[4];
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line, field_22;
    tagSYM *sym;                                        // 0x24
    union {
        tagSYM *reg;                                    // 0x28
        __int64 intValue;                               // 0x28, of a constant
    };
    union {
        struct { Tuple *src, *dst; };                   // 0x30
    };
    char field_38[0x10];
    unsigned short intrinsic;                           // 0x48

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static void Unlink(Tuple *);
    static Tuple *GetListTail(Tuple *);
    static __int64 FixIval(__int64, TupleType);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
};
#pragma pack(pop)

struct TupleBase {
    virtual int virtual_function_to_aid_debuggability();
    char field_4[0x20];
};
class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    __forceinline RegTuple() { ((Tuple *)this)->kind = 1; }
};
class OpTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[0x1c];
    __forceinline OpTuple() { ((Tuple *)this)->kind = 12; }
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04
    Tuple *tail;                                        // 0x08
    unsigned short flags, field_e;                      // 0x0c
    Tuple *list;                                        // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
// The chain of trees that enclose the operator.
struct TreeNode {
    int kind;                                           // 0x00
    TreeNode *parent;                                   // 0x04
    char field_8[8];
    TreeNode *left;                                     // 0x10
};
struct TreeState {
    char field_0[0x34];
    TreeNode *current;                                  // 0x34
};

struct ReaderThread {
    Tuple *freeRegs;                                    // 0x7ac: free RegTuples
    char field_7b0[0x7fc - 0x7b0];
    Tuple *freeOps;                                     // 0x7fc: free OpTuples
    char field_800[0x850 - 0x800];
    tagMOD *module;                                     // 0x850
    char field_854[0xdcbc - 0x854];
    unsigned short line;                                // 0xdcbc: the current line
    char field_dcbe[0x108e0 - 0xdcbe];
    TreeState *trees;                                   // 0x108e0
    int field_108e4;
    tagTUPSTACK *freeStacks;                            // 0x108e8
    char field_108ec[0x123f4 - 0x108ec];
    int field_123f4;                                    // 0x123f4
};
extern __declspec(thread) ReaderThread tls_7ac;
extern TupleType g_103ea4cc, g_103ea4bc, g_103ea4b4, g_103ea4d8;
extern TupleType g_103f3870;                            // the type of a comparison
extern const int Vex_Opcodes[];

Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *__fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
void __fastcall RdrCheckLongAddrAux(Tuple *, int);
Tuple *__fastcall SduRemoveNoEffect(Tuple *, int);
unsigned char FPMOperationIsAllowed(FPMOperation op);
tagSYM *__fastcall SymAlloc(unsigned char);
tagSYM *__fastcall SymMakeTmpReg(TupleType);
unsigned long __fastcall MapOpcode(unsigned long);

// The kind tests keep their mask in a local: the original has `and`, not `test`.
static __forceinline int KindIn(const Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
// By value, with the assertion of the pointer: each use reads the field again (docs/codegen.md).
static __forceinline Tuple *DefinitionIn(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline unsigned short IntrinsicOf(Tuple *t) { unsigned short number = t->intrinsic; __assume(t != 0); return number; }
static __forceinline int IsPointer(TupleType type) { return type.BaseType() == 3 || type.BaseType() == 4; }

// RdrTupStackPop (0x10113740), inlined.
static __forceinline Tuple *PopStack(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *list = s->head->next;
    if (list)
        list->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = tls_7ac.freeStacks;
    tls_7ac.freeStacks = s;
    return list;
}

// Tuple::InsertListAfter, inlined.
static __forceinline void InsertListAfterInline(Tuple *where, Tuple *list)
{
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        Tuple *last = list;
        for (Tuple *t = last->next; t; t = t->next)
            last = t;
        last->next = next;
        next->prev = last;
    }
}

// RdrTopStackMerge (0x10176540), inlined.
static __forceinline void RdrTopStackMerge(tagTUPSTACK **stack, Tuple **left, Tuple **right)
{
    *right = RdrTopStackDst(*stack, 0, g_103ea4cc);

    Tuple *tail = (*stack)->tail;
    tagTUPSTACK *pre = (*stack)->prelist;
    (*stack)->prelist = 0;
    tagTUPSTACK *post = (*stack)->postlist;
    (*stack)->postlist = 0;
    Tuple *code = PopStack(stack);

    *left = RdrTopStackDst(*stack, 0, g_103ea4cc);

    tagTUPSTACK *s = *stack;
    tagTUPSTACK *p = s->prelist;
    tagTUPSTACK *next;
    if (!p) {
        s->prelist = pre;
    } else if (pre) {
        for (;;) {
            next = p->next;
            if (!next)
                break;
            p = next;
        }
        p->next = pre;
    }
    if (post) {
        s = *stack;
        p = s->postlist;
        s->postlist = post;
        if (p) {
            for (;;) {
                next = post->next;
                if (!next)
                    break;
                post = next;
            }
            post->next = p;
        }
    }
    if (code) {
        InsertListAfterInline((*stack)->tail, code);
        (*stack)->tail = tail;
    }
}

// type_aryth (0x10163160), inlined: the type the operands of an arithmetic operator are brought to.
static __forceinline TupleType ArithmeticType(TupleType a, TupleType b)
{
    unsigned ca = a.BaseType();
    if (ca == 3 || ca == 4) {
        if (IsPointer(b)) {
            unsigned short size = a.size() > b.size() ? a.size() : b.size();
            b.bits = (size & 0xfff) | 0x1000;
            return b;
        }
        return a;
    }
    unsigned cb = b.BaseType();
    if (cb == 3 || cb == 4)
        return b;
    if (!FPMOperationIsAllowed(FPM_OP_1C) && !FPMOperationIsAllowed(FPM_OP_24) && ca == 5 && cb == 5)
        return g_103ea4d8;
    if (a.bits == b.bits)
        return a;
    if (ca == 5) {
        if (cb != 5)
            return a;
        return a.size() >= b.size() ? a : b;
    }
    if (cb == 5)
        return b;
    unsigned short sa = a.size(), sb = b.size();
    if (sa < sb)
        return b;
    if (sa > sb)
        return a;
    if (ca == 2)
        return a;
    if ((tls_7ac.module->flags_388 & 4) && sa == sb && ca != 6 && ca != 7)
        return a;
    return b;
}

static __forceinline int IsCommutative(unsigned long op)
{
    if (op == OP_ADD)                                   // tested before the switch, as the profile had it
        return 1;
    switch (op) {
    case OP_ADD: case OP_MUL: case OP_AND: case OP_OR: case OP_XOR: case OP_53F: case OP_540:
        return 1;
    }
    return 0;
}

// Whether the operator stands below a tree that has to keep it.
static __forceinline int InKeptTree()
{
    TreeNode *t = tls_7ac.trees->current;
    if (t->kind == 0x27)
        return 1;
    for (;;) {
        TreeNode *parent = t->parent;
        if (!parent)
            return 0;
        if (parent->kind == 0x28 && parent->left == t)
            return 1;
        t = parent;
        if (!t)
            return 0;
    }
}

static __forceinline int IsAllOnes(Tuple *t)
{
    unsigned __int64 mask = (unsigned __int64)-1 >> ((8 - t->type.size()) * 8);
    return ((unsigned __int64)t->intValue & mask) == mask;
}

// The instruction that sets a register, or the base register of a memory operand.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    if (KindIn(t, 6) && DefinitionIn(t->sym))
        return DefinitionIn(t->sym);
    if (KindIn(t, 0x60) && SrcOf(t) && KindIn(SrcOf(t), 6) && DefinitionIn(SrcOf(t)->sym))
        return DefinitionIn(SrcOf(t)->sym);
    return 0;
}

// Alignment is encoded as one plus the exponent.
static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}
static __forceinline unsigned char RestrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) && (1i64 << (unsigned char)(alignment - 1)) > 8)
        return EncodeAlignment(8);
    return alignment;
}
// SymMakeTmpReg (0x100a8bc0), inlined for the binary operators.
static __forceinline tagSYM *MakeTmpSymInline(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->storage = 3;
    sym->base = sym;
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? EncodeAlignment((type.bits & 0xfff) * 2 - 1) : EncodeAlignment(8);
    sym->alignment = RestrictAlignment(alignment, type);
    return sym;
}

static __forceinline unsigned char UsesVex(tagMOD *module) { unsigned char vex = module->vex; __assume(module != 0); return vex; }

template<class T> static __forceinline Tuple *AllocateTuple(Tuple *&list)
{
    Tuple *p = list;
    if (p) {
        list = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return (Tuple *)::new(p) T;
}

static __forceinline unsigned long MapOpcodeInline(unsigned long op)
{
    if (UsesVex(tls_7ac.module) && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}

static __forceinline void AppendMemRefRegsInline(Tuple *t)
{
    for (Tuple *p = t->src; p; p = p->next) {
        if (KindIn(p, 0x60) && !(p->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, p);
    }
    for (Tuple *p = t->dst; p; p = p->next) {
        if (KindIn(p, 0x60) && !(p->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, p);
    }
}

// Tuple::MakeTmpBinary (0x100bf6e0), inlined.
static __forceinline Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *left, Tuple *right, Tuple *where)
{
    tagSYM *sym = MakeTmpSymInline(type);
    Tuple *dst = AllocateTuple<RegTuple>(tls_7ac.freeRegs);
    dst->opcode = OP_REG;
    dst->type = type;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = AllocateTuple<OpTuple>(tls_7ac.freeOps);
    t->flags |= 1;
    t->opcode = MapOpcodeInline(op);
    t->type = type;
    t->dst = Tuple::UseLeaf(dst);
    t->src = Tuple::UseLeaf(left);
    t->src->next = Tuple::UseLeaf(right);
    AppendMemRefRegsInline(t);
    Tuple::Insert insert = Tuple::InsertListAfter;
    if (insert)
        InsertListAfterInline(where, t);
    t->line = tls_7ac.line;
    dst->sym->definition = t;
    return t;
}

// Tuple::MakeTmpCompare (0x10163110), inlined.
static __forceinline Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *left, Tuple *right, Tuple *where)
{
    TupleType result = g_103f3870;
    tagSYM *sym = SymMakeTmpReg(result);
    Tuple *dst = AllocateTuple<RegTuple>(tls_7ac.freeRegs);
    dst->opcode = MapOpcode(OP_REG);
    dst->type = result;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = AllocateTuple<OpTuple>(tls_7ac.freeOps);
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = Tuple::UseLeaf(dst);
    t->src = Tuple::UseLeaf(left);
    t->src->next = Tuple::UseLeaf(right);
    Tuple::AppendSrcInstrMemRefRegs(t);
    Tuple::Insert insert = Tuple::InsertListAfter;
    if (insert)
        insert(where, t);
    t->line = tls_7ac.line;
    dst->sym->definition = t;
    return t;
}

static __forceinline int IsPlainScalar(Tuple *t)
{
    unsigned base = t->type.BaseType();
    return ((1 << base) & 0x1e) && base != 3 && base != 4;
}
// RdrCheckBasedComp, inlined: an address compared with a number is a long address.
static __forceinline void RdrCheckBasedComp(Tuple *left, Tuple *right, int bothPointers)
{
    if (right->kind == 7)
        RdrCheckLongAddrAux(left, 0);
    if (left->kind == 7)
        RdrCheckLongAddrAux(right, 0);
    if (!bothPointers) {
        if (IsPlainScalar(right))
            RdrCheckLongAddrAux(left, 0);
        if (IsPlainScalar(left))
            RdrCheckLongAddrAux(right, 0);
    }
}

// @ 0x10148f10 open 91% layout: the original was compiled with a profile, which moves its rare blocks (34 of the missing instructions are jumps); left and right are read from the frame there at each use, ours keeps them in registers, and a search over registers does not converge (a guessed profile makes it worse)
void __fastcall RdrBinaryOp(tagTUPSTACK **stack, unsigned long op, int keepOrder)
{
    Tuple *right;
    Tuple *left;
    TupleType type;
    int bothPointers = 0;

    RdrTopStackMerge(stack, &left, &right);
    if (op == OP_SHR || op == OP_SHL) {
        type = left->type;
        if (!tls_7ac.field_123f4)
            RdrAddCvts(&right, right->type, &(*stack)->tail);
        else if (right->type.size() > 4)
            RdrAddCvts(&right, (right->type.bits & 0x1f000) == 0x2000 ? g_103ea4b4 : g_103ea4bc, &(*stack)->tail);
        RdrAddCvts(&left, type, &(*stack)->tail);
    } else {
        type = ArithmeticType(left->type, right->type);
        bothPointers = IsPointer(left->type) && IsPointer(right->type);
        if (op == OP_COMPARE && (IsPointer(type) || bothPointers))
            type.bits = (type.bits & 0xfff) | 0x2000;
        RdrAddCvts(&left, type, &(*stack)->tail);
        RdrAddCvts(&right, type, &(*stack)->tail);
        if (left->type.size() != right->type.size())
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x14ca);
    }

    if (left->kind == 7 && IsCommutative(op) && !keepOrder) {
        Tuple *t = left;
        left = right;
        right = t;
    }

    if (right->kind == 7 && !keepOrder && (tls_7ac.field_123f4 || !InKeptTree())) {
        int neutral = 0;
        if (op == OP_SUB) {                             // tested before the switch, as the profile had it
            neutral = right->intValue == 0;
        } else switch (op) {
        case OP_ADD:
            if (KindIn(left, 6) && DefinitionIn(left->sym) && DefinitionIn(left->sym)->kind == 0x12
                && IntrinsicOf(DefinitionIn(left->sym)) == 0xba5)
                DefinitionIn(left->sym)->intrinsic = 0xba6;
            while (KindIn(left, 6) && DefinitionIn(left->sym)) {
                Tuple *def = DefinitionIn(left->sym);
                if (def->opcode != OP_ADD || KindOf(def->src->next) != 7 || !TupleType::EquivType(type, def->src->type))
                    break;
                if (!(left->operandFlags & 0x40))
                    Tuple::Free(left);
                left = Tuple::Copy(def->src, 0);
                __int64 sum = def->src->next->intValue + right->intValue;
                _ReadWriteBarrier();                    // the sum is made in registers, not added in memory
                right->intValue = sum;
                right->intValue = Tuple::FixIval(right->intValue, right->type);
                if ((*stack)->tail == def)
                    (*stack)->tail = def->prev;
                Tuple::Unlink(def);
                Tuple::Free(def);
            }
            // fall through
        case OP_SUB: case OP_SHL: case OP_XOR: case OP_SHR:
            neutral = right->intValue == 0;
            break;
        case OP_MUL: case OP_DIV:
            neutral = right->intValue == 1;
            break;
        case OP_AND:
            neutral = IsAllOnes(right);
            break;
        case OP_OR:
            if (right->intValue == 0) {
                neutral = 1;
            } else if (IsAllOnes(right)) {
                Tuple *def = DefinitionOf(left);
                if (!(left->operandFlags & 0x40))
                    Tuple::Free(left);
                if (right->operandFlags & 0x40)
                    right = Tuple::Copy(right, 0);
                if (def) {
                    SduRemoveNoEffect(def, 0);
                    (*stack)->tail = Tuple::GetListTail((*stack)->head);
                }
                tagTUPSTACK *s = *stack;
                Tuple::InsertListAfter(s->tail, right, 0);
                s->tail = right;
                (*stack)->flags |= 0x80;
                return;
            }
            break;
        }
        if (neutral) {
            if (!(right->operandFlags & 0x40))
                Tuple::Free(right);
            if (left->operandFlags & 0x40)
                left = Tuple::Copy(left, 0);
            tagTUPSTACK *s = *stack;
            InsertListAfterInline(s->tail, left);
            s->tail = left;
            (*stack)->flags |= 0x80;
            return;
        }
    }

    Tuple *t;
    if (op == OP_COMPARE) {
        t = MakeTmpCompare(OP_COMPARE, type, left, right, (*stack)->tail);
        RdrCheckBasedComp(t->src, t->src->next, bothPointers);
    } else {
        t = MakeTmpBinary(op, type, left, right, (*stack)->tail);
    }
    (*stack)->tail = t;
}
