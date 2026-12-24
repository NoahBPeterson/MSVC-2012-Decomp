// The operand trees of the expression optimizer (optimize.obj). OptExpr hands OptExpr2 the trees under a root it keeps
// as it stands; OptExpr2 optimises such a tree the way OptExpr does a root, but leaves weighing and rebuilding to
// OptExpr. OptEndOfPureExpr says whether a tuple is kept as it stands or may be part of a pure expression, and whether
// the expression ends there.
// The profile had OptExpr2 compiled for size and OptEndOfPureExpr for speed: the pragmas around OptEndOfPureExpr give
// each function the original's choice.
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type (6 and 7: blocks); bits 0..11: the size in bytes
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d: 1 for an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c: 0x80 an operand read as an address (OptExpr2's second argument)
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;                // +0x24 of a leaf
        unsigned char mode;         // +0x24 of an instruction: 1 kept as it stands, 2 a pure expression
    };
    tagSYM *reg;                    // +0x28 of a leaf: the register it was given
    int field_2c;
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;
    Tuple *field_3c;

    static void Unlink(Tuple *t);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
};

// The symbol behind a register or temporary leaf.
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // +0x08: 3 for a temporary
    char field_9[3];
    tagSYM *base;                   // +0x0c: the symbol this one is part of; itself when it stands alone
    int field_10;
    int field_14;
    Tuple *definition;              // +0x18: the one tuple that defines it, when it has only one
    char field_1c[0xc];
    long offset;                    // +0x28
};

// The compiler's thread-local state, from the start of the thread's block, with the fields used here.
struct OptState {
    char field_0[0xf6f0];
    unsigned char field_f6f0;       // when set, every pure tree ends at its root
    char field_f6f1[3];
    int optPass;                    // +0xf6f4: the OptFuncExpr pass (1 or 2) while it runs, else 0
    char field_f6f8[0x123f4 - 0xf6f8];
    int field_123f4;                // when set, a float paren keeps its convert
};
extern __declspec(thread) OptState tls_0;
extern unsigned g_103e81f0;         // a TupleType word: the type of a float paren that OptPopParenConvert may pop

Tuple *__fastcall OptExpr2(Tuple *t, int address);
Tuple *__fastcall OptPureExpr(Tuple *t, int address);
int __fastcall OptEndOfPureExpr(Tuple *t, Tuple *use);
void __fastcall OptFindPureExpr(Tuple *t);
Tuple *__fastcall OptZapDummyAssign(Tuple *t, Tuple *parent);
Tuple *__fastcall OptPopParenConvert(Tuple *t);

enum {
    OPCOUNT = 0x4f5,                // machine opcodes are 1 .. OPCOUNT - 1
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPPAREN = 0x517,
};

#define IS_REG(t)  ((1 << (t)->kind) & 0x6)     // kinds 1 and 2: register or temporary
static __forceinline int KindMask(const Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// A symbol's only definition. The assertion keeps a test and a later use as two reads, as in the original.
static __forceinline Tuple *DefinitionOf(const tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}

static __forceinline int HasDefinition(const tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition != 0;
}
#define HAS_TREE(t) (KindMask(t, 6) && HasDefinition((t)->sym))
#define HAS_DEF2(t) (KindMask(t, 6) && (t)->sym->definition)
#define HAS_DEF(t) (IS_REG(t) && (t)->sym->definition)

// The bodies of Tuple::Unlink and Tuple::DetachInstrMemRefRegs (tuple.obj; src/tuple/splice.cpp and
// src/tuple/memref_operands.cpp). The profile had both inlined where OptExpr2 finishes a pure expression, and called
// where it keeps the tuple as it stands.
static __forceinline void UnlinkTuple(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

static __forceinline void DetachMemRefRegs(Tuple *instr)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (KindMask(p, 0x60))
            p->operandFlags |= 0x8000;
    // Address-only leaves leave the operand list.
    Tuple *prev = 0, *next;
    for (Tuple *p = instr->src; p; p = next) {
        next = p->next;
        if (KindMask(p, 0x60))
            p->operandFlags |= 0x8000;
        if (KindMask(p, 0xffe) && (p->operandFlags & 0x80)) {
            prev->next = next;
            p->next = 0;
        } else {
            prev = p;
        }
    }
}

// @ 0x100b92d0 open 89% inline: the profile inlined the pure-expression path's Tuple::Unlink and Tuple::DetachInstrMemRefRegs (c2force inline ?Unlink@Tuple@@SIXPAV1@@Z#2 yes and ?DetachInstrMemRefRegs@Tuple@@SIXPAV1@@Z#2 yes: 80%, with frame align on 82%); frame: the 8-aligned frame with 12 bytes of locals (frame:align=on); regalloc: the original keeps the zero in ebx (a constant web this build never makes, so it compares definitions in memory and reads them again) and spills t, address and def; other: and where ours has test, 1 << kind computed again for each test; layout: the profile's block order, a kind-switch compare tree that tests 13 first, and the 117-byte cold piece
Tuple *__fastcall OptExpr2(Tuple *t, int address)
{
    switch (t->kind) {
    case 13: case 14: case 15: case 17: case 18: case 19: case 20:
        t->mode = 1;
        break;
    default:
        if (t->opcode == OPASSIGN && (t->type.BaseType() == 6 || t->type.BaseType() == 7))
            t->mode = 1;
        else
            OptEndOfPureExpr(t, 0);         // sets the mode
        break;
    }

    Tuple *s, *next;
    if (t->mode == 1) {
        // Kept as it stands: only the trees of its operands are optimised.
        Tuple::Unlink(t);
        for (s = t->src; s; s = s->next)
            if (HAS_TREE(s))
                OptExpr2(DefinitionOf(s->sym), (s->operandFlags >> 7) & 1);
        Tuple::DetachInstrMemRefRegs(t);
        return t;
    }

    // A pure expression: an operand's tree that ends a pure expression of its own is optimised on its own, the others
    // are gathered into this one.
    for (s = t->src; s; s = s->next) {
        if (s->operandFlags & 0x80)
            continue;
        if (HAS_TREE(s)) {
            Tuple *def = DefinitionOf(s->sym);
            if (OptEndOfPureExpr(def, s))
                OptExpr2(def, (s->operandFlags >> 7) & 1);
            else
                OptFindPureExpr(def);
        } else if (KindMask(s, 0x60)) {
            if (s->dst && HAS_TREE(s->dst))
                OptExpr2(DefinitionOf(s->dst->sym), 1);
            if (s->src && HAS_TREE(s->src))
                OptExpr2(DefinitionOf(s->src->sym), 1);
        }
    }
    UnlinkTuple(t);
    DetachMemRefRegs(t);
    for (s = t->dst; s; s = next) {
        next = s->next;
        if (KindMask(s, 0x60) && s->src && HAS_TREE(s->src)) {
            Tuple *base = OptExpr2(DefinitionOf(s->src->sym), 1);
            if (base->opcode == OPASSIGN || base->opcode == OPLOAD) {
                Tuple *leaf = OptZapDummyAssign(s, 0);
                if (leaf != s)
                    Tuple::ReplaceDst(t, s, leaf);
            }
        }
    }
    t = OptPureExpr(t, address);
    if (t->opcode == OPPAREN && t->type.bits == g_103e81f0 && !tls_0.field_123f4)
        t = OptPopParenConvert(t);
    return t;
}

static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(t != 0);
    return reg;
}
#pragma optimize("t", on)
// @ 0x100b9590 forced 0,1,2,3,7,8,9,10,11,12,13,27,28,14,15,16,17,18,19,20,40,21,22,23,38,24,25,26,29,30,31,32,33,34,35,39~,4,5,6,36,37~/41,42,43,44,45; counts entry=5000 fill L6#1=1/1000 L6#2=1/1000 L6#4=1/100 L27#3=1/1000 L27#4=1000/1 L29#1=1000/1 L37#3=1000/1 L38#1=1/0 L27#1=0/1 L15#1=3/1 L6#3=0/1 L11#5=1/10 @127=0 @128=1 L31#1=9/10 L19#2=1/10 L19#1=1/0 v@1=1:100,2:50,3:100,9:3000,10:1; reg t449 eax; headmerge L15#1 off
int __fastcall OptEndOfPureExpr(Tuple *t, Tuple *use)
{
    Tuple *dst = t->dst;
    // Kept as it stands (mode 1), and so the end of the expression above it: machine instructions, calls, anything
    // with a side effect, a temporary that was given a register other than its own place, intrinsics, and memory
    // whose index has a tree or that has no base.
    if ((t->opcode && t->opcode < OPCOUNT) || t->kind == 14 || Tuple::QuerySideEffectHelper(t, 1)) {
        t->mode = 1;
        return 1;
    }
    if (dst->kind == 1 && RegOf(dst) && dst->sym->kind == 3 && dst->sym->definition && RegOf(dst)
        && (RegOf(dst)->base != dst->sym->base || RegOf(dst)->offset != dst->sym->offset)) {
        t->mode = 1;
        return 1;
    }
    if (t->kind == 0x12) {
        t->mode = 1;
        return 1;
    }
    if (KindMask(t, 0x60) && ((t->dst && HAS_DEF2(t->dst)) || !t->src)) {
        t->mode = 1;
        return 1;
    }

    // A pure expression (mode 2). It still ends here for a block type or more than one destination; outside
    // OptFuncExpr, an operand at an offset makes it a kept tuple after all.
    t->mode = 2;
    if (tls_0.field_f6f0 || t->type.BaseType() == 6 || t->type.BaseType() == 7 || dst->next)
        return 1;
    if (!tls_0.optPass) {
        for (Tuple *s = t->src; s; s = s->next)
            if (HAS_DEF2(s) && s->sym->offset) {
                t->mode = 1;
                return 1;
            }
    }
    // A temporary that is part of a larger symbol ends it when the use is wider or unknown.
    if (HAS_DEF(dst) && dst->sym->base != dst->sym) {
        if (!use)
            return 1;
        if (use->type.Size() > dst->type.Size())
            return 1;
    }
    // So do a few opcodes that keep their own tree.
    switch (t->opcode) {
    case 0x50f: case OPPAREN: case 0x51c: case 0x51d: case 0x553:
        return 1;
    }
    return 0;
}
#pragma optimize("", on)
