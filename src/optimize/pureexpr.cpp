// build: /O2 /Oy-
// The optimizer of one pure expression tree (optimize.obj). OptExpr hands it a root whose operands may be temporaries
// that other pure trees define. OptPureExpr gives the root a temporary of its own, merges those trees into it, runs
// three rounds of rewrites over the merged tree, each until nothing changes, and gives the root its destination back.
//
// The profile inlined most of what this function calls. The helpers below that carry the name of a function of the DLL
// have its text: Tuple::MakeTmpReg (src/tuple/subq_100a7260.cpp), Tuple::ReplaceDst with ReplaceAndUnlinkDst and
// GCSetPtrRefTuple (src/tuple/edits.cpp, src/gc/ptr_ref.cpp), Tuple::AppendSrc (src/tuple/subq_100bebc0.cpp), OptTree
// (src/optimize/opttree.cpp), OptCleanupHelper (src/optimize/subq_10170ba0.cpp) with FactUnary
// (src/factor/operands.cpp) and SymFree (src/sym/symfree_b39.cpp). The operand loop is that of OptBuildTree
// (src/optimize/subq_100b8db0.cpp).
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

enum tagMEMPOOL { MP_HEAP = 0 };
enum FPMOperation { FPM_FACTOR = 5, FPM_POP_FLOAT_CONVERT = 0x1f };

struct tagSYMBOL;
struct tagBV;

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (5: x87 float)
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;

// The symbol behind a register or temporary operand.
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;          // +0x04: the front end's symbol
    unsigned char kind;         // +0x08: 3 for a temporary, 16 for a freed symbol
    unsigned char field_9;
    unsigned char flags;        // +0x0a: 0x40: holds a reference the garbage collector follows
    unsigned char field_b;
    tagSYM *base;               // +0x0c: the base of its equivalence class; itself when it stands alone
    tagSYM *nextEquiv;          // +0x10: the next member of the class
    int field_14;
    Tuple *definition;          // +0x18: the single tuple that defines it, when it has one
    int field_1c;
    unsigned long number;       // +0x20
    unsigned size;              // +0x24
    int field_28;
    tagSYM *freeNext;           // +0x2c
    unsigned char alignment;    // +0x30: one plus the exponent
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d: 1 for an instruction, 0x80 for a garbage-collected pointer
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    Tuple *prev;                // +0x18
    unsigned operandFlags;      // +0x1c
    unsigned short line;        // +0x20
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24 of a leaf
        unsigned char mode;     // +0x24 of an instruction: 2 for a pure expression
    };
    tagSYM *reg;                // +0x28
    int field_2c;
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
    // +0x38: bit 0 is set here on an unsigned add, sub or mul root, and on a merged tree whose value is narrowed to
    // its temporary's size and widened again by the root's convert.
    unsigned char expressionFlags;

    TupleType &get_tupleType();
    void set_isGcPtrRef(unsigned char value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *t);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *memref);
    static void UnlinkMemRefRegs(Tuple *t, Tuple *memref);
    static void TransferSrcs(Tuple *to, Tuple *from);
    static unsigned char IsOpcodeCommutative(unsigned long opcode);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void DetachInstrMemRefRegs(Tuple *t);
    static void Free(Tuple *t);
};

// A register operand as the free list hands it out: the base carries the vfptr.
struct TupleBase {
    __forceinline TupleBase() {}
    virtual int virtual_function_to_aid_debuggability();
    TupleBase *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;
    int field_14[4];
};
class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline RegTuple() {}
    tagSYM *sym;                // +0x24
    tagSYM *reg;                // +0x28
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    char field_0[0x2c];
    tagSYM *freeTemps;          // +0x2c
    tagSYM *freeFrame;          // +0x30
    tagSYM *freeGlobals;        // +0x34
    tagSYM *freeOther;          // +0x38
    char field_3c[4];
    tagBV *frameKeys;           // +0x40
    tagBV *globalKeys;          // +0x44
    tagBV *field_48;            // +0x48
};

// The compiler's thread-local state, from the start of the thread's block, with the fields used here.
struct PureExprState {
    char field_0[0x7ac];
    TupleBase *freeRegTuples;   // +0x7ac
    char field_7b0[0xf6ec - 0x7b0];
    int changed;                // +0xf6ec: a rewrite changed the tree
    char field_f6f0[8];
    int round;                  // +0xf6f8: the round OptPureExpr is in, 1 to 3, else 0 (OptTree factors in round 2)
    char field_f6fc[0x11534 - 0xf6fc];
    tagBESYMTAB *symbols;       // +0x11534
    char field_11538[0x123f4 - 0x11538];
    int wvm;                    // +0x123f4: converts are kept as lengthen and shorten pairs
};
extern __declspec(thread) PureExprState tls_0;
extern TupleType g_103e81f0;     // two TupleType words: a float convert from the second to the first may be popped
extern TupleType g_103e81fc;

__declspec(noreturn) void __cdecl fatal(int, ...);
char *getmem(unsigned pool, unsigned bytes);
tagSYM *SymAlloc(unsigned char pool);
void SymSetSyDef(tagSYM *sym, Tuple *t);
void SSSetBESym(tagSYMBOL *symbol, tagSYM *sym);
void SbvClrBit(tagBV *bv, unsigned long bit);
unsigned long MapOpcode(unsigned long opcode);
unsigned char FPMIsTupAssociative(unsigned long opcode);
unsigned char FPMOperationIsAllowed(FPMOperation operation);
void FactCanonSort(Tuple *t);
Tuple *Factoring(Tuple *t, Tuple *parent);
int OptEndOfPureExpr(Tuple *t, Tuple *use);
Tuple *OptBuildTree(Tuple *t);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent);
// noalias: it reads *address and does not keep the address (src/optimize/bitfieldstores_b201.cpp), as the original's
// whole-program link knew; the caller then does not load dst again after its later calls.
__declspec(noalias) Tuple *OptBitfieldStores(Tuple *t, Tuple **address);
Tuple *OptTree(Tuple *t, Tuple *parent);
Tuple *OptTdCanonTree(Tuple *t, Tuple *parent);
Tuple *OptPopLengthConvert(Tuple *t, Tuple *convert, Tuple *parent);
Tuple *OptPopFloatConvert(Tuple *t, Tuple *convert, Tuple *parent);
Tuple *OptPeeps(Tuple *t, Tuple *parent);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptPushLengthConvert(Tuple *t, Tuple *parent, int address);
Tuple *OptCleanupHelper(Tuple *t, Tuple *parent, int address);
Tuple *OptLengthenShorten(Tuple *src, Tuple *t);
Tuple *OptPopShortenConvert(Tuple *t, Tuple *parent);
Tuple *OptFoldConvert(Tuple *t, Tuple *parent);
Tuple *OptLiftSrc(Tuple *src, Tuple *t);
int OptDistrib(Tuple **t, unsigned long opcode, Tuple *parent);
void OptRemoveLengthenShorten(Tuple *src, Tuple *t);
Tuple *OptFinalPeeps(Tuple *t, Tuple *parent);

enum {
    OPREG = 0x4fb,
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPAND = 0x531,
    OPSHR = 0x537,
    OPCMP = 0x53d,
    OPCALL = 0x545,
    OPINTRINSIC = 0x553,
};

// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int KindMask(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
#define IS_REG(t)  KindMask(t, 0x6)     // kinds 1 and 2: register or temporary
#define IS_MEM(t)  KindMask(t, 0x60)    // kinds 5 and 6: memory through a base and an index
#define IS_LEAF(t) KindMask(t, 0xffe)   // kinds 1 to 11

// Each use reads the symbol anew, as the original does.
static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(t != 0);
    return sym;
}

// The tuple that defines a temporary: every member of its equivalence class is told when it has more than one.
#define SET_DEFINITION(s, t) \
    if ((s)->base->nextEquiv) SymSetSyDef((s), (t)); else (s)->definition = (t)

// Alignment is encoded as one plus the exponent.
static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    return (unsigned char)(bits + 1);
}
static __forceinline unsigned char RestrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) && (1i64 << (unsigned char)(alignment - 1)) > 8)
        return EncodeAlignment(8);
    return alignment;
}

static __forceinline Tuple *MakeTmpReg(TupleType type)
{
    TupleType ty(type);
    tagSYM *sym = SymAlloc(3);
    sym->type = ty;
    sym->size = ty.bits & 0xfff;
    sym->kind = 3;
    sym->base = sym;
    unsigned char alignment = ((unsigned short)ty.bits & 0xfff)
        ? EncodeAlignment((ty.bits & 0xfff) * 2 - 1) : EncodeAlignment(8);
    sym->alignment = RestrictAlignment(alignment, ty);

    TupleType regType(type);
    TupleBase *memory = tls_0.freeRegTuples;
    if (memory) {
        tls_0.freeRegTuples = memory->next;
        memset(memory, 0, sizeof(RegTuple));
    } else {
        memory = (TupleBase *)getmem(MP_HEAP, sizeof(RegTuple));
    }
    memory->allocationFlags |= 1;
    memory->kind = 1;
    RegTuple *reg = ::new (memory) RegTuple;
    reg->sym = sym;
    reg->reg = sym;
    reg->opcode = OPREG;
    reg->type = regType;
    return (Tuple *)reg;
}

static __forceinline void CopyPtrRef(Tuple *t, Tuple *src)
{
    if (IS_REG(src) && (src->sym->flags & 0x40))
        t->set_isGcPtrRef(1);
}

// Site tells the two calls of ReplaceDst apart: the profile ordered the tests of the switch differently in each copy,
// and a forced count names a copy by its function.
template <int Site> static __forceinline void GCSetPtrRefTuple(Tuple *t)
{
    switch (t->opcode) {
    case 0x32:
    case OPCMP:
        CopyPtrRef(t, t->src);
        break;
    case OPASSIGN:
    case OPLOAD:
        CopyPtrRef(t, t->src);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case OPCALL:
    case OPINTRINSIC:
        if (IS_REG(t->dst)) {
            if (t->flags & 0x80)
                t->dst->sym->flags |= 0x40;
            if (t->dst->sym->flags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
}

template <int Site> static __forceinline Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *replacement)
{
    Tuple *leaf = Tuple::UseLeaf(replacement);
    leaf->next = old->next;
    old->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = leaf;
    else
        t->dst = leaf;
    old->next = 0;
    if (IS_LEAF(old))
        old->operandFlags &= ~0x40;
    if (IS_MEM(old))
        Tuple::UnlinkMemRefRegs(t, old);
    if (IS_MEM(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple<Site>(t);
    return leaf;
}
template <int Site> static __forceinline Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = ReplaceAndUnlinkDst<Site>(t, old, leaf);
    Tuple::Free(old);
    return result;
}

// Operands behind the real ones: registers of a memory reference and sets of symbols.
static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (IS_LEAF(t) && ((unsigned char)t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
}
// The last operand in front of the auxiliary ones.
static __forceinline Tuple *LastRealOperand(Tuple *t)
{
    if (!t || IsAuxiliary(t))
        return 0;
    for (Tuple *last = t; last; last = last->next) {
        if (!last->next || IsAuxiliary(last->next))
            return last;
    }
    return 0;
}
// The operand of `list` that `leaf` goes behind, 0: the front.
static __forceinline Tuple *FindPlace(Tuple *t, Tuple *leaf, Tuple *list)
{
    if (IsAuxiliary(leaf)) {
        if (t->kind == 0xe && !(leaf->kind == 0xb && (leaf->operandFlags & 0x100)))
            return Tuple::GetListTailBeforeVolatilePas(list);
        return Tuple::GetListTail(list);
    }
    if (t->kind == 0xe && leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1)
        return Tuple::GetListTailBeforeVolatilePas(list);
    return LastRealOperand(list);
}
static __forceinline void AppendSrc(Tuple *t, Tuple *leaf)
{
    if (IS_LEAF(leaf))
        leaf = Tuple::UseLeaf(leaf);
    Tuple *rest = t->src;
    Tuple *place = FindPlace(t, leaf, rest);
    if (place) {
        rest = place->next;
        place->next = leaf;
    } else
        t->src = leaf;
    if (IS_MEM(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        while (Tuple *following = leaf->next)
            leaf = following;
        leaf->next = rest;
    }
}

// Types whose subtractions stay: base type 5, and 12 and 13 up to 16 bytes.
static __forceinline bool KeepsSubtraction(const TupleType &type)
{
    return type.BaseType() == 5 || (type.BaseType() == 12 && type.Size() <= 16)
        || (type.BaseType() == 13 && type.Size() <= 16);
}

// The definition of an operand's temporary; each use reads the field anew, as the original does.
static __forceinline Tuple *DefOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(sym != 0);
    return sym->definition;
}

// The opcode, through a function: with t->opcode itself in any of the four places in OptPureExpr that call it, the test
// there comes out in other blocks.
static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    return t->opcode;
}

// Reads the type word of its own, after the loop below.
static __forceinline unsigned BitsOf(Tuple *t)
{
    const unsigned &bits = t->type.bits;
    __assume(&bits != 0);
    return bits;
}
// Whether the operands of an instruction all have its size (a leaf has none).
static __forceinline bool SourcesHaveSize(Tuple *t)
{
    if (t->flags & 1) {
        for (Tuple *src = t->src; src; src = src->next)
            if (src->type.Size() != t->type.Size())
                return false;
    }
    return true;
}
static __forceinline bool IsSmaller(const TupleType &a, const TupleType &b)
{
    return a.Size() < b.Size();
}
// May the operands of `tree` become operands of `t`?
static __forceinline bool IsSameAssociative(Tuple *t, Tuple *tree)
{
    if (t->type.bits != tree->type.bits || !SourcesHaveSize(tree))
        return false;
    if ((BitsOf(t) & 0x1f000) == 0x5000)
        return t->opcode == tree->opcode && FPMIsTupAssociative(tree->opcode);
    return t->opcode == tree->opcode && Tuple::IsOpcodeCommutative(tree->opcode);
}

// OptTree, in line for the root of rounds 1 and 2; the subtrees go through the function.
template <int Round> static __forceinline Tuple *OptRootTree(Tuple *t, Tuple *parent)
{
    int factor;
    if (tls_0.round == 2 && ((t->type.bits & 0x1f000) != 0x5000 || FPMOperationIsAllowed(FPM_FACTOR)))
        factor = 1;
    else
        factor = 0;
    FactCanonSort(t);
    if (factor || t->opcode == OPCMP) {
        t = Factoring(t, parent);
        FactCanonSort(t);
    }
    if (!IS_LEAF(t)) {
        Tuple *next;
        for (Tuple *src = t->src; src; src = next) {
            next = src->next;
            if (!IS_LEAF(src)) {
                Tuple *convert = OptTree(src, t);
                if (convert->opcode == OPCONVERT) {
                    if (factor) {
                        Tuple *result = OptPopLengthConvert(t, convert, parent);
                        if (result) {
                            if (result == t)
                                return OptTree(t, parent);
                            OptTree(t, result);
                            return result;
                        }
                    }
                    if (convert->type.bits == g_103e81f0.bits && convert->src->type.bits == g_103e81fc.bits &&
                        FPMOperationIsAllowed(FPM_POP_FLOAT_CONVERT)) {
                        Tuple *result = OptPopFloatConvert(t, convert, parent);
                        if (result)
                            return result;
                    }
                }
            }
        }
    }
    return OptConstFold(OptPeeps(t, parent), parent);
}

// A sum whose operands are all negations becomes the negation of the sum.
static __forceinline Tuple *FactUnary(Tuple *expr, Tuple *parent, unsigned long)
{
    for (Tuple *src = expr->src; src; src = src->next)
        if (src->opcode != OPNEG)
            return expr;
    Tuple *next;
    for (Tuple *src = expr->src; src; src = next) {
        next = src->next;
        OptLiftSrc(src, expr);
    }
    Tuple *unary = OptInsertUnary(OPNEG, expr, parent);
    tls_0.changed = 1;
    return OptPeeps(unary, parent);
}

// Undoes what the subtrees left in this tuple: distributes, factors or folds it.
static __forceinline Tuple *OptFixup(Tuple *t, Tuple *parent)
{
    if (tls_0.wvm)
        t = OptPopShortenConvert(t, parent);
    switch (t->opcode) {
    case OPCONVERT:                     // fold convert(convert)
        if (tls_0.wvm)
            return OptFoldConvert(t, parent);
        break;
    case OPADD:                         // factor a unary operand
        return FactUnary(t, parent, 0);
    case OPSHR:                         // a shift right of an and: distribute it
        if (t->src->opcode == OPAND)
            OptDistrib(&t, OPAND, parent);
        break;
    case OPCMP:
        return t;
    }
    return t;
}

// OptCleanupHelper, in line for the root; the subtrees go through the function.
static __forceinline Tuple *OptCleanupRoot(Tuple *t, Tuple *parent, int address)
{
    t = OptPushLengthConvert(t, parent, address);
    int childAddress = 0;
    if (!IS_LEAF(t) && address) {
        switch (t->opcode) {
        case OPCONVERT: case OPNEG:
        case OPADD: case OPSUB: case OPMUL:
            childAddress = 1;
        }
    }
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (!IS_LEAF(src))
            OptCleanupHelper(src, t, childAddress);
        else if (tls_0.wvm)
            OptLengthenShorten(src, t);
    }
    t = OptFixup(t, parent);
    if (!tls_0.wvm || t->opcode != OPCONVERT)
        t = OptPeeps(t, parent);
    t = OptConstFold(t, parent);
    if (tls_0.wvm && !IS_LEAF(t)) {
        for (Tuple *src = t->src; src; src = next) {
            next = src->next;
            OptRemoveLengthenShorten(src, t);
        }
    }
    return t;
}

static __forceinline void SymFree(tagSYM *s)
{
    unsigned char symKind = s->kind;        // before the symbol: the order of the two stores
    tagSYMBOL *symbol = s->symbol;
    if (symbol)
        SSSetBESym(symbol, 0);
    do {
        tagSYM *part = s->nextEquiv;
        unsigned long number = s->number;
        s->kind = 16;
        switch (symKind) {
        case 3:
            s->freeNext = tls_0.symbols->freeTemps;
            tls_0.symbols->freeTemps = s;
            break;
        case 4: case 5:
            SbvClrBit(tls_0.symbols->frameKeys, number);
            s->freeNext = tls_0.symbols->freeFrame;
            tls_0.symbols->freeFrame = s;
            break;
        case 7: case 8:
            SbvClrBit(tls_0.symbols->globalKeys, number);
            SbvClrBit(tls_0.symbols->field_48, number);
            s->freeNext = tls_0.symbols->freeGlobals;
            tls_0.symbols->freeGlobals = s;
            break;
        case 9: case 10: case 11:
            s->freeNext = tls_0.symbols->freeOther;
            tls_0.symbols->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = part;
    } while (s);
}

// The source file the fatal errors name.
#define OPTIMIZE_C L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\optimize.c"

// @ 0x100ab090 forced 0,1,81,82,2,3,58,59,7,8,9,10,11,13,61,15,16,17,19,20,21,22,23^,24,25,140,141,142,26,71,27,29,69,70,145,215,30,64,32,34,35,36,329,330,308,309,318,311,319,314,262,263,264,271,272,265,266,273,275,278,279,285,281,282,39,40,41,42,44,45,46,75,76,48,77,78,79,80,49,50,51,53,54,155,90,91,92,156,208,157,148,149,150,160,161,162,163,151,152,153,84,139,96,126,183,127,128,186,130,131,133,134,135,136,137,85,86,87,106,107,108,109,110,111,326,324,112,113,114,115,117,118,176,218^,219,220,221,246,247,248,249,119,120,193,194,195,197,257,178,165,166,167,172,173,212,169,322,323,307,276,289,290,277,291,292,293,294,303,304,299,300,301,302,280,241,242,243,244,245,345,346,250,251,260,261,258,259,65,101,102,103,201,202,203,225,37,38,93,94,121,122,123,124,125,95,177~,310,315,316,317~,184,185,33,104,209,210,211,238,234,235,236,237,338,47,55,56,57,129,286,204,205,52,18,174,312,313~,207,147,158,159,88,89,170,164,154~,320,321,331,332,334,336,239,240,253,341,342,180,181,182,223,224,343,138~,231,232,233,252,60,213,214~,255,256~,168,347,348,179,254,14,325/4,5,6,66,67,68,12,62,63,83,72,28,144,143,146,31,333,335,274,295,296,297,298,267,268,269,270,337,305,306,287,283,284,288,73,74,99,98,100,199,200,226,227,216,217,230,339,340,105,187,132,344,188,189,190,191,192,228,229,97,171,349,350,351,352,327,328,116,175,222,206,196,198,43; lines docs/forced/100ab090.txt
Tuple *OptPureExpr(Tuple *t, int address)
{
    // The root computes into a temporary of its own while it is optimised; its destination comes back at the end.
    Tuple *dst = Tuple::Copy(t->dst, MP_HEAP);
    unsigned short line = t->line;
    ReplaceDst<0>(t, t->dst, MakeTmpReg(t->dst->type));
    SET_DEFINITION(SymOf(t->dst), t);

    int negate = 0;
    if ((t->type.bits & 0x1f000) == 0x2000) {
        switch (t->opcode) {
        case OPADD:
        case OPSUB:
        case OPMUL:
            t->expressionFlags |= 1;
            break;
        }
    }

    // Each operand that is a temporary of another pure tree is replaced by that tree, converted to the temporary's
    // type when the types differ. A subtraction becomes an addition whose operands after the first are negated, and
    // an operand with the root's own associative operator and type hands the root its operands.
    Tuple *src = t->src, *next;
    t->src = 0;
    for (; src; src = next) {
        next = src->next;
        src->operandFlags &= ~0x40;
        src->next = 0;
        Tuple *tree;
        if (IS_REG(src) && DefOf(src) && (tree = DefOf(src), tree->mode == 2) && !OptEndOfPureExpr(tree, src)) {
            tree = OptBuildTree(tree);
            if (tree != src) {
                unsigned long opcode = OpcodeOf(t);
                // the original reads the opcode again after the call
                if (((OpcodeOf(t) != OPCONVERT && t->type.bits != tree->type.bits)
                        || (OpcodeOf(t) == OPCONVERT && !TupleType::EquivType(src->type, tree->type)
                            && (opcode = OpcodeOf(t), true)))
                    && tree->opcode != OPCMP) {
                    if (IsSmaller(src->type, tree->type) && opcode == OPCONVERT
                        && t->type.Size() > src->type.Size())
                        tree->expressionFlags |= 1;
                    tree = OptInsertConvert(tree, 0, src->type);
                }
                if (tree != src)
                    Tuple::Free(src);
            }
            src = tree;
        }
        switch (t->opcode) {
        case OPADD:
            if (negate) {
                src = OptInsertUnary(OPNEG, src, 0);
                negate = 0;
            }
            break;
        case OPSUB:
            if (!KeepsSubtraction(t->get_tupleType())) {
                t->opcode = MapOpcode(OPADD);
                negate = 1;
            }
            break;
        }
        if (IsSameAssociative(t, src)) {
            Tuple::TransferSrcs(t, src);
            Tuple::Free(src);
        } else
            AppendSrc(t, src);
    }
    if (t->opcode == OPASSIGN)
        OptBitfieldStores(t, &dst);

    // Round 1: OptTree sorts, peepholes and folds each node bottom up (it factors only compares in this round), then
    // the tree is put in its top-down canonical form; again while a rewrite changed something.
    tls_0.round = 1;
    int count = 0;
    do {
        if (++count > 1000)
            fatal(1, OPTIMIZE_C, 0x289);
        tls_0.changed = 0;
        t = OptTdCanonTree(OptRootTree<1>(t, 0), 0);
    } while (tls_0.changed && !IS_LEAF(t));

    // Round 2: OptTree again, which now factors every node but an x87 one where the floating-point model forbids it.
    tls_0.round = 2;
    count = 0;
    if (!IS_LEAF(t)) {
        do {
            if (++count > 1000)
                fatal(1, OPTIMIZE_C, 0x29d);
            tls_0.changed = 0;
            t = OptRootTree<2>(t, 0);
        } while (tls_0.changed && !IS_LEAF(t));
    }

    // Round 3: the converts (lengthen and shorten, OptPushLengthConvert), negations, distributing, peepholes.
    tls_0.round = 3;
    count = 0;
    if (!IS_LEAF(t)) {
        do {
            if (++count > 1000)
                fatal(1, OPTIMIZE_C, 0x2b0);
            tls_0.changed = 0;
            t = OptCleanupRoot(t, 0, address);
        } while (tls_0.changed && !IS_LEAF(t));
    }
    tls_0.round = 0;
    if (!IS_LEAF(t)) {
        t = OptFinalPeeps(t, 0);
        FactCanonSort(t);
    }

    if (IS_LEAF(t)) {
        // The tree came down to a leaf: an assignment of it to the destination takes its place.
        t = Tuple::MakeUnary(OPASSIGN, dst->type, dst, t, 0, 0);
        if (!IS_LEAF(t)) {
            Tuple::DetachInstrMemRefRegs(t);
            t->mode = 2;
        }
        t->line = line;
    } else {
        SymFree(t->dst->sym->base);
        ReplaceDst<1>(t, t->dst, dst);
    }
    if (IS_REG(dst) && dst->sym->definition) {
        SET_DEFINITION(dst->sym, t);
    }
    return t;
}
