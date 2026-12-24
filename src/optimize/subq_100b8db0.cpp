// build: /O2 /Oy-
// OptBuildTree: the expression that computes an operand's temporary becomes the operand itself (optimize.obj).
struct tagSYM;

enum TyBaseType { TY_FLOAT = 2 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    int field_20;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char expressionFlags;  // 0x38

    static void Free(Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void TransferSrcs(Tuple *, Tuple *);
    static unsigned char IsOpcodeCommutative(unsigned long);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[15];
    Tuple *def;                     // 0x18, of a temporary with one definition
};

Tuple *OptBuildTree(Tuple *t);
int OptEndOfPureExpr(Tuple *t, Tuple *use);
Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
unsigned long MapOpcode(unsigned long opcode);
unsigned char FPMIsTupAssociative(unsigned long opcode);

enum { OP_CONVERT = 0x514, OP_NEG = 0x516, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e, OP_BITCAST = 0x53d };

// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Operands behind the real ones: registers of a memory reference and sets of symbols.
static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (IsKind(t, 0xffe) && ((unsigned char)t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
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
    if (IsKind(leaf, 0xffe))
        leaf = Tuple::UseLeaf(leaf);
    Tuple *rest = t->src;
    Tuple *place = FindPlace(t, leaf, rest);
    if (place) {
        rest = place->next;
        place->next = leaf;
    } else
        t->src = leaf;
    if (IsKind(leaf, 0x60) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        while (Tuple *next = leaf->next)
            leaf = next;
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
    return sym->def;
}

// The assertion after the read keeps the opcode in a register.
static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    unsigned long opcode = t->opcode;
    __assume(t != 0);
    return opcode;
}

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
    if ((t->type.bits & 0x1f000) == 0x5000)
        return t->opcode == tree->opcode && FPMIsTupAssociative(tree->opcode);
    return t->opcode == tree->opcode && Tuple::IsOpcodeCommutative(tree->opcode);
}

// @ 0x100b8db0 forced 0,1,2,3,10,11,4,5,6,7,8,9,48,33,34,60~,59,14,15,16,35,36,17,41,42,43,44,21,37,23,24,25,26,64,71,72,65,66,67,80,81,82,93,94,83,84,95,96,97,22,12,13,31,29,30,54,55,56,77,78,79,89,90,91,32,45,46,47~,38,73,74,92,57,58~,103,104,105,106,61,62,68,85,86,87,88,98,102,99,100,101/107,108,109,110,49,50,51,75,76,18,52,69,70,53,19,20,39,63,27,28,40; lines docs/forced/100b8db0.txt
Tuple *OptBuildTree(Tuple *t)
{
    int negate = 0;
    if ((t->type.bits & 0x1f000) == 0x2000) {
        switch (t->opcode) {
        case OP_ADD:
        case OP_SUB:
        case OP_MUL:
            t->expressionFlags |= 1;
        }
    }
    Tuple *src = t->src;
    t->src = 0;
    Tuple *next;
    for (; src; src = next) {
        next = src->next;
        src->operandFlags &= ~0x40;
        src->next = 0;
        Tuple *tree;
        if (IsKind(src, 6) && DefOf(src) && (tree = DefOf(src), *(unsigned char *)&tree->sym == 2)
            && !OptEndOfPureExpr(tree, src)) {
            tree = OptBuildTree(tree);
            if (tree != src) {
                unsigned long opcode = OpcodeOf(t);
                // the original reads the opcode again after the call
                if (((OpcodeOf(t) != OP_CONVERT && t->type.bits != tree->type.bits)
                        || (OpcodeOf(t) == OP_CONVERT && !TupleType::EquivType(src->type, tree->type)
                            && (opcode = OpcodeOf(t), true)))
                    && tree->opcode != OP_BITCAST) {
                    if (IsSmaller(src->type, tree->type) && opcode == OP_CONVERT
                        && t->type.Size() > src->type.Size())
                        tree->expressionFlags |= 1;
                    tree = OptInsertConvert(tree, 0, src->type);
                }
                if (tree != src)
                    Tuple::Free(src);
            }
        } else
            tree = src;
        unsigned long op = t->opcode - OP_ADD;     // 0: addition, 1: subtraction
        if (op == 0) {
            if (negate) {
                tree = OptInsertUnary(OP_NEG, tree, 0);
                negate = 0;
            }
        } else if (--op == 0) {
            if (!KeepsSubtraction(t->type)) {
                t->opcode = MapOpcode(OP_ADD);
                negate = 1;
            }
        }
        if (IsSameAssociative(t, tree)) {
            Tuple::TransferSrcs(t, tree);
            Tuple::Free(tree);
        } else
            AppendSrc(t, tree);
    }
    return t;
}
