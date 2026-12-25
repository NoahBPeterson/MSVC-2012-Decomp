// build: ltcg /O2
// RdrBinaryOp (reader.obj): makes the tuple of a binary or a compare operator from the two values on top of the
// reader's stack, after bringing them to one type and dropping an operation with a neutral constant.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern const unsigned short g_1002a820[];               // the name of this source file

enum FPMOperation { FPM_OP_1C = 0x1c, FPM_OP_24 = 0x24 };
enum {
    OP_REG = 0x4fb,
    OP_ADD = 0x52c, OP_SUB, OP_MUL, OP_52F, OP_SHL, OP_AND, OP_OR, OP_XOR, OP_DIV,
    OP_SHR = 0x537, OP_COMPARE = 0x53d, OP_53F = 0x53f, OP_540
};

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType() {}
    __forceinline explicit TupleType(unsigned b) : bits(b) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short size() const { return (unsigned short)(bits & 0xfff); }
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
    Tuple *src, *dst;                                   // 0x30

    char field_38[0x10];
    unsigned short intrinsic;                           // 0x48

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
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
    char field_4[8];
    unsigned char kind;                                 // 0x0c
    char field_d[0x17];
    __forceinline TupleBase(unsigned char k) : kind(k) {}
};
class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    __forceinline RegTuple() : TupleBase(1) {}
};
class OpTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[0x1c];
    __forceinline OpTuple() : TupleBase(12) {}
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
struct ThreadBlock { char field_0[0x7ac]; ReaderThread state; };
__declspec(thread) ThreadBlock tls_0;
#define tls_7ac tls_0.state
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

// The real bodies of 0x100b8a80, 0x10178970, 0x100ae740 and 0x100cce90, not inlined here: the caller keeps values in
// the registers that they leave alone, and rereads less, as they store nothing (the last two).
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}
__declspec(noinline) __int64 Tuple::FixIval(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }

static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Whether the tuple is of one of the kinds in the mask. The value leaves through a local, so that the original's `and`
// stands here, not a `test`.
static __forceinline int KindIn(const Tuple *t, int kinds)
{
    int mask = 1 << t->kind & kinds;
    if (!mask)
        return 0;
    return mask;
}
// Small readers, most with a true __assume: each use reads the field again (docs/codegen.md).
static __forceinline Tuple *DefinitionIn(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline __int64 ValueOf(Tuple *t) { __int64 value = t->intValue; __assume(t != 0); return value; }
static __forceinline Tuple *SrcOf(Tuple *t) { return t->src; }
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short number = t->intrinsic;
    __assume(t != 0);
    return number;
}
// Site only tells the copies of an inlined helper apart: each has its own counts (docs/forced/10148f10.txt).
template<int Site> static __forceinline int IsPointer(TupleType type)
{
    return type.BaseType() == 3 || type.BaseType() == 4;
}

static __forceinline unsigned short CurrentLine()
{
    unsigned short line = tls_7ac.line;
    __assume(line <= 0xffff);
    return line;
}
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
template<int Site> static __forceinline void InsertListAfterInline(Tuple *where, Tuple *list)
{
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        Tuple *last = list;
        while (Tuple *t = last->next)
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
    if (!p) {
        s->prelist = pre;
    } else if (pre) {
        for (; p->next; p = p->next) {
        }
        p->next = pre;
    }
    if (post) {
        s = *stack;
        p = s->postlist;
        s->postlist = post;
        if (p) {
            for (; post->next; post = post->next) {
            }
            post->next = p;
        }
    }
    if (code) {
        InsertListAfterInline<0>((*stack)->tail, code);
        (*stack)->tail = tail;
    }
}

// type_aryth (0x10163160), inlined: the type the operands of an arithmetic operator are brought to.
static __forceinline TupleType ArithmeticType(TupleType a, TupleType b)
{
    unsigned ca = a.BaseType();
    if (ca == 3 || ca == 4) {
        if (IsPointer<0>(b)) {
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
        if (cb == 5)
            return a.size() >= b.size() ? a : b;
        return a;
    }
    if (cb == 5)
        return b;
    unsigned short sb = b.size(), sa = a.size();        // b first, as the original reads them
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
    do {
        if (!t->parent)
            return 0;
        if (t->parent->kind == 0x28 && t->parent->left == t)
            return 1;
        t = t->parent;
    } while (t);
    return 0;
}

static __forceinline int IsAllOnes(Tuple *t)
{
    unsigned __int64 value = ValueOf(t);
    unsigned __int64 mask = (unsigned __int64)-1 >> ((8 - t->type.size()) * 8);
    return (value & mask) == mask;
}

// The same question written out: with KindIn the copies in DefinitionOf come out differently.
static __forceinline int HasKind(const Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    kinds &= 1 << kind;
    return kinds;
}
// The instruction that sets a register, or the base register of a memory operand.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    if (HasKind(t, 6) && DefinitionIn(t->sym))
        return DefinitionIn(t->sym);
    if (HasKind(t, 0x60) && SrcOf(t) && HasKind(SrcOf(t), 6) && DefinitionIn(SrcOf(t)->sym))
        return DefinitionIn(SrcOf(t)->sym);
    return 0;
}

// Alignment is encoded as one plus the exponent (added in a byte of its own, as the original does).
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

static __forceinline unsigned char UsesVex(tagMOD *module)
{
    unsigned char vex = module->vex;
    __assume(module != 0);
    return vex;
}

template<class T, int Site> static __forceinline Tuple *AllocateTuple(Tuple *&list)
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
    Tuple *dst = AllocateTuple<RegTuple, 0>(tls_7ac.freeRegs);
    dst->opcode = OP_REG;
    dst->type = type;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = AllocateTuple<OpTuple, 1>(tls_7ac.freeOps);
    t->flags |= 1;
    t->opcode = MapOpcodeInline(op);
    t->type = type;
    t->dst = Tuple::UseLeaf(dst);
    t->src = Tuple::UseLeaf(left);
    t->src->next = Tuple::UseLeaf(right);
    AppendMemRefRegsInline(t);
    Tuple::Insert insert = Tuple::InsertListAfter;
    if (insert)
        InsertListAfterInline<1>(where, t);
    t->line = CurrentLine();
    dst->sym->definition = t;
    return t;
}

// Tuple::MakeTmpCompare (0x10163110), inlined.
static __forceinline Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *left, Tuple *right, Tuple *where)
{
    TupleType result = g_103f3870;
    tagSYM *sym = SymMakeTmpReg(result);
    Tuple *dst = AllocateTuple<RegTuple, 2>(tls_7ac.freeRegs);
    dst->opcode = MapOpcode(OP_REG);
    dst->type = result;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = AllocateTuple<OpTuple, 3>(tls_7ac.freeOps);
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
    t->line = CurrentLine();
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

// Puts one more tuple behind the code of a stack entry.
static __forceinline void AppendTuple(tagTUPSTACK *s, Tuple *t)
{
    Tuple::InsertListAfter(s->tail, t, 0);
    s->tail = t;
}

// @ 0x10148f10 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,93,94,95,96,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,101,102,103,104,124,126,128,51,52,121,122,115,165,166,116,117,73,74,97,98,99,118,119,120,144,109,110,111,112,113,127,134,135,167,168,169,170,171,172,173,125,140,141,175,176,100,114,129,130,107,108,105,106,136,137,138,139,161,162,164,123,131,132,133,174,157,158,159,160,145,146,148,191,180,156,152,153,179,149,150,151,142,143,147~,177,178,154,155,181,183,184,185,163/186,187,188,189,190,192,193,194,195,196,197,198,199,200,182,217,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232; cse L7#28 off; prio _def$1#2 4; prio _bits$1#1 7; prio s3292 8; prio _base$1#1 9; prio _def$1#2 10; prio _type$1 11; prio _sym$1#1 16; prio _last$1#2 17; prio _base$1#2 18; prio _t$1#3 19; prio _next$1#1 24; prio _p$1#2 72; prio _stack$1 98; prio _t$1#6 99; prio _kind$1#4 114; prio _p$1#2 130; prio s3273 131; prio s3307 134; prio _sb$1 144; prio _p$1#5 146; prio _last$1#3 151; prio s3270 152; prio _s$1#3 153; prio s3281 154; prio s3304 155; prio _def$1#3 156; prio _bothPointers$1 184; reg _result$1#1 edi; reg s3245#1 edi; reg _def$1#1 ecx; reg s3270#1 eax; reg s3273#1 eax; reg t2707#3 edi; reg s3296#3 eax; reg _keepOrder$1#1 edx; reg _keepOrder$1#2 ecx; slot $T6338 -16; slot _type$1$6249 -12; slot $T6323 -12; counts entry=10026199 fill vflags@1=2 v@1=2:825,4:36749,6:900,10:423,12:36,16:382,19:5028 L8#1=28306/9997893 L8#2=9992623/5270 L10#1=0/33576 L17#1=1509275/8483348 L17#2=8202919/280429 L18#1=8901696/1090927 L18#2=60678/1030249 L18#3=797624/232625 L22#1=9992623/0 L26#1=9809460/216739 L26#3=0/215114 L32#1=836244/9189955 L32#2=0/9189955 L32#3=0/9189955 L32#4=2659600/6530355 L44#1=5255/0 L61#2=61003/33201 L63#1=32959/242 L63#2=242/0 L66#1=26231/95010 L66#2=61325/33685 L69#1=32637/1048 L69#3=806/0 L71#1=806/0 L76#1=0/806 L83#1=889679/4652512 L86#1=1774688/4755667 L87#1=0/4755667 L89#1=4754618/1049 L101#1=4175310/1095222; lines docs/forced/10148f10.txt
void __fastcall RdrBinaryOp(tagTUPSTACK **stack, unsigned long op, int keepOrder)
{
    Tuple *right;
    Tuple *left;
    unsigned type;                                      // the bits of a TupleType: as an object the frame differs
    int bothPointers = 0;

    RdrTopStackMerge(stack, &left, &right);
    if (op == OP_SHR || op == OP_SHL) {
        type = left->type.bits;
        if (!tls_7ac.field_123f4)
            RdrAddCvts(&right, right->type, &(*stack)->tail);
        else if (right->type.size() > 4)
            RdrAddCvts(&right, (right->type.bits & 0x1f000) == 0x2000 ? g_103ea4b4 : g_103ea4bc, &(*stack)->tail);
        RdrAddCvts(&left, TupleType(type), &(*stack)->tail);
    } else {
        type = ArithmeticType(left->type, right->type).bits;
        bothPointers = IsPointer<1>(left->type) && IsPointer<0>(right->type);
        if (op == OP_COMPARE && (IsPointer<2>(TupleType(type)) || bothPointers))
            type = (type & 0xfff) | 0x2000;
        RdrAddCvts(&left, TupleType(type), &(*stack)->tail);
        RdrAddCvts(&right, TupleType(type), &(*stack)->tail);
        if (left->type.size() != right->type.size())
            assert(g_1002a820, 0x14ca);
    }

    if (KindOf(left) == 7 && IsCommutative(op) && !keepOrder) {     // the reader: left is read on its own here
        Tuple *t = left;
        left = right;
        right = t;
    }

    if (right->kind == 7 && !keepOrder && (tls_7ac.field_123f4 || !InKeptTree())) {
        int neutral = 0;
        switch (op) {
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
                    right = Tuple::Copy(right, MEMPOOL_DEFAULT);
                if (def) {
                    SduRemoveNoEffect(def, 0);
                    tagTUPSTACK *top = *stack;
                    top->tail = Tuple::GetListTail(top->head);
                }
                AppendTuple(*stack, right);
                (*stack)->flags |= 0x80;
                return;
            }
            break;
        case OP_ADD:
            if (KindIn(left, 6) && DefinitionIn(left->sym)) {
                Tuple *def = DefinitionIn(left->sym);
                if (def->kind == 0x12 && IntrinsicOf(def) == 0xba5)
                    def->intrinsic = 0xba6;
            }
            while (KindIn(left, 6) && DefinitionIn(left->sym)) {
                Tuple *def = DefinitionIn(left->sym);
                if (def->opcode != OP_ADD || KindOf(def->src->next) != 7
                    || !TupleType::EquivType((const TupleType &)type, def->src->type))
                    break;
                if (!(left->operandFlags & 0x40))
                    Tuple::Free(left);
                left = Tuple::Copy(def->src, MEMPOOL_DEFAULT);
                right->intValue = def->src->next->intValue + ValueOf(right);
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
        }
        if (neutral) {
            if (!(right->operandFlags & 0x40))
                Tuple::Free(right);
            if (left->operandFlags & 0x40)
                left = Tuple::Copy(left, MEMPOOL_DEFAULT);
            Tuple *value = left;                        // read once: left lies in memory
            tagTUPSTACK *s = *stack;
            InsertListAfterInline<0>(s->tail, value);
            s->tail = value;
            (*stack)->flags |= 0x80;
            return;
        }
    }

    Tuple *t;
    if (op == OP_COMPARE) {
        t = MakeTmpCompare(OP_COMPARE, TupleType(type), left, right, (*stack)->tail);
        RdrCheckBasedComp(t->src, t->src->next, bothPointers);
    } else {
        t = MakeTmpBinary(op, TupleType(type), left, right, (*stack)->tail);
    }
    (*stack)->tail = t;
}
