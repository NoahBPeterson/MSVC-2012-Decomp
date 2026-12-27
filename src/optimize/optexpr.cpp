// build: /O2 /Oy-
// The per-tree driver of the expression optimizer (optimize.obj). OptFuncExpr hands it every expression root, in both
// of its passes; opeq, SSA constant propagation, OptInstrExpr, Lur and BuildQuestion call it too.
//
// A root is either kept as it stands (calls, intrinsics, branches, anything with a side effect: its operand trees are
// optimised one by one through OptExpr2) or treated as a pure expression: its single-definition operands are merged
// into one tree by OptPureExpr, which canonicalises (OptTdCanonTree), folds constants (OptConstFold), factors and
// peepholes it. Either way OptLeftWeightTree then weighs the tree and sorts the operands of its commutative operators,
// and OptRebuildTuples makes tuples of it again.
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type (5: x87 float); bits 0..11: the size in bytes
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
    Tuple *field_3c;                // +0x3c: of a branch, its condition setters; of OPINSTRLIST, the instructions

    static void Unlink(Tuple *t);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *GetListTail(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static void Free(Tuple *t);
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
    char field_0[0xf6e4];
    Tuple *insertPoint;             // +0xf6e4: the tuple that followed the statement before it was unlinked
    Tuple *statement;               // +0xf6e8: the return or branch whose operand tree is optimised, else 0
    int field_f6ec;
    unsigned char field_f6f0;       // +0xf6f0: when set, every pure tree ends at its root
    char field_f6f1[3];
    int optPass;                    // +0xf6f4: the OptFuncExpr pass (1 or 2) while it runs, else 0
    char field_f6f8[5];
    unsigned char isDouble;         // +0xf6fd: the tree computes an x87 value of 8 bytes or more
    char field_f6fe[0x123f4 - 0xf6fe];
    int field_123f4;                // when set, a float paren keeps its convert
};
extern __declspec(thread) OptState tls_0;
extern TupleType g_103e81f0;         // a TupleType word: the type of a float paren that OptPopParenConvert may pop

Tuple *__fastcall OptExpr(Tuple *t);
Tuple *__fastcall OptExpr2(Tuple *t, int address);
Tuple *__fastcall OptPureExpr(Tuple *t, int address);
int __fastcall OptEndOfPureExpr(Tuple *t, Tuple *use);
void __fastcall OptFindPureExpr(Tuple *t);
Tuple *__fastcall OptLeftWeightTree(Tuple *t);
Tuple *__fastcall OptRebuildTuples(Tuple *t);
Tuple *__fastcall OptZapDummyAssign(Tuple *t, Tuple *parent);
Tuple *__fastcall OptPopParenConvert(Tuple *t);

enum {
    OPCOUNT = 0x4f5,                // machine opcodes are 1 .. OPCOUNT - 1
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPPAREN = 0x517,
    OPRET = 0x528,                  // the return: its operand is the value returned
    OPCBRANCH = 0x546,              // a branch on a value: the value is its second operand
    OPINSTRLIST = 0x58d,            // an instruction list (IsInstructionList); 0x58e is one of its instructions
};

// The mask is kept in a local for the original's `and`, and the kind in one of its own, which lets each test shift anew
// (docs/codegen.md).
static __forceinline int KindMask(const Tuple *t, int kinds)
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
static __forceinline Tuple *DefOf(Tuple *t);
#define HAS_DEF(t) (IS_REG(t) && DefOf(t))

// A branch on a condition: with condition setters, or one of the compare-and-branch opcodes.
#define IS_COND_BRANCH(t) ((t)->kind == 0x11 && ((t)->field_3c || (t)->opcode == 0x54d \
    || ((t)->opcode > 0x5bb && (t)->opcode < 0x71d && (t)->opcode != 0x627 && (t)->opcode != 0x63f \
        && (t)->opcode != 0x6ae && (t)->opcode != 0x6af)))

// Tuple::Unlink (src/tuple/splice.cpp), which the original's profile inlined at both calls.
static __forceinline void UnlinkTuple(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// Each use reads the definition anew, as the original does.
static __forceinline Tuple *DefOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(sym != 0);
    return sym->definition;
}

static __forceinline Tuple *SrcOf(const Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline int HasNext(const Tuple *t)
{
    __assume(t != 0);
    return t->next != 0;
}

// The assertion after the read keeps the symbol in a register.
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(t != 0);
    return reg;
}

// OptEndOfPureExpr (src/optimize/optexpr2.cpp) is written inline inside OptExpr below at the call that wants only the
// mode, so a profile count line on OptExpr reaches its switch and branches directly.

// @ 0x100a76a0 forced 0,1,2,55,56,57,3,4,11,12,22,76,77,13,53,14,78,79,95,96,130,151,145,146,147,148,149,161,182,173,174,176,179,180,24,36,37,69,70,83,38,39,40,41,42,43,44,46,47,48,49,51,92,52,89,90,91,61,62,63,64,65,33~,6,7,8,153,16,17,18,81,82,177,178,116,117,15,54,23,25,26,27,28,29,30,31,32,80,94,157,158,168,169,170,171,172,71,104,105,125,175~,59,60,97,93,162,163,164,165,181~,166,19,20,45,72,73,74,75,126,127,128,129,84,85,107,108,109,134,135,121,122,50,101,102,103,123,5,9,10,124,144,154,155,156,167,66,67,68,106,58,98,113,114,115,138,34,35/21,86,87,88,118,119,120,152,99,139,142,143,140,141,100,136,137,131,132,159,160,133,150,110,111,112; frame align on; counts entry=1000 fill v@1=1:5000,2:50,3:300,4:50,5:50,6:50,7:300 v@2=1:8000,2:300 v@3=0:50,1:5000,2:50 L15#1=900/100; prio t1880 first; reg t1880 ebx; prio _next$1 first; prio _dst$1 first; reg _s$5 edi; reg _next$1 edi; reg _prev$1 esi; reg _dst$1 edi; reg t1936#1 edi; reg t1936#2 ecx; reg t1913 edx; reg _reg$1 edx; reg t1908 edx; reg _instr$1 edx; reg _instr$2 edx; reg _sym$1#11 eax; reg _sym$1#13 eax; reg _sym$1#14 eax; reg _sym$1#15 eax; prio t1849 last; reg _kind$1#17 al; ftail L78#1 off
Tuple *__fastcall OptExpr(Tuple *t)
{
    // Whether the tree computes a double: for a conditional branch, the value it tests decides.
    Tuple *typed = t;
    tls_0.isDouble = 0;
    if (IS_COND_BRANCH(t) && HasNext(t->src) && HAS_DEF(t->src->next))
        typed = DefOf(SrcOf(t)->next);
    // The size is read from the low 16-bit word of the type, as OptEndOfPureExpr reads it.
    if ((typed->type.bits & 0x1f000) == 0x5000 && typed->type.Size() >= 8)
        tls_0.isDouble = 1;

    // A return or a branch is optimised through the tree of its value.
    int address = 0;
    switch (t->opcode) {
    case OPRET:
        if (t->src->kind == 6) {
            if (!HAS_DEF(t->src->src))
                return t;
            tls_0.statement = t;
            address = 1;
            t = DefOf(t->src->src);
        } else {
            if (!HAS_DEF(t->src))
                return t;
            tls_0.statement = t;
            t = DefOf(t->src);
        }
        break;
    case OPCBRANCH:
        tls_0.statement = t;
        t = DefOf(t->src->next);
        break;
    case OPINSTRLIST: {
        Tuple *instr;
        if (t->field_3c) {
            Tuple *p;
            for (p = Tuple::GetListTail(t->field_3c); p; p = p->prev)
                if ((p->flags & 1) && p->opcode == 0x58e)
                    break;
            instr = p->src;
            if (!HAS_DEF(instr))
                return t;
        } else {
            instr = t->src;
            if (!HAS_DEF(instr))
                return t;
        }
        OptExpr(DefOf(instr));
        return t;
    }
    default:
        tls_0.statement = 0;
        break;
    }

    if (!t->src)
        return t;
    tls_0.insertPoint = t->next;
    switch (t->kind) {
    case 13: case 14: case 15: case 17: case 18: case 19: case 20:
        t->mode = 1;
        break;
    default:
        if (t->opcode == OPASSIGN && (t->type.BaseType() == 6 || t->type.BaseType() == 7))
            t->mode = 1;
        else {
            Tuple *dst = t->dst;
            int isEnd = 0;
            if ((t->opcode && t->opcode < OPCOUNT) || t->kind == 14 || Tuple::QuerySideEffectHelper(t, 1)) {
                t->mode = 1;
                isEnd = 1;
            } else {
                if (dst->kind == 1 && RegOf(dst) && dst->sym->kind == 3 && dst->sym->definition && RegOf(dst)) {
                    if (RegOf(dst)->base == dst->sym->base) {
                        if (RegOf(dst)->offset != dst->sym->offset) {
                            t->mode = 1;
                            isEnd = 1;
                        }
                    } else {
                        t->mode = 1;
                        isEnd = 1;
                    }
                }
                if (!isEnd) {
                    if (t->kind == 0x12) {
                        t->mode = 1;
                        isEnd = 1;
                    } else if (IS_MEM(t) && ((t->dst && HAS_DEF(t->dst)) || !t->src)) {
                        t->mode = 1;
                        isEnd = 1;
                    } else {
                        t->mode = 2;
                        if (tls_0.field_f6f0 || t->type.BaseType() == 6 || t->type.BaseType() == 7 || dst->next) {
                            isEnd = 1;
                        } else {
                            if (!tls_0.optPass) {
                                for (Tuple *s = t->src; s; s = s->next)
                                    if (HAS_DEF(s) && s->sym->offset) {
                                        t->mode = 1;
                                        isEnd = 1;
                                        break;
                                    }
                            }
                            if (!isEnd && (!HAS_DEF(dst) || dst->sym->base == dst->sym)) {
                                switch (t->opcode) {
                                case 0x50f: case OPPAREN: case 0x51c: case 0x51d: case 0x553:
                                    isEnd = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    }

    Tuple *s, *next;
    if (t->mode == 1) {
        UnlinkTuple(t);
        for (s = t->src; s; s = s->next)
            if (HAS_DEF(s))
                OptExpr2(DefOf(s), (s->operandFlags >> 7) & 1);
        Tuple::DetachInstrMemRefRegs(t);
    } else {
        for (s = t->src; s; s = s->next) {
            if (s->operandFlags & 0x80)
                continue;
            if (HAS_DEF(s)) {
                Tuple *def = DefOf(s);
                if (OptEndOfPureExpr(def, s))
                    OptExpr2(def, (s->operandFlags >> 7) & 1);
                else
                    OptFindPureExpr(def);
            } else if (IS_MEM(s)) {
                if (s->dst && HAS_DEF(s->dst))
                    OptExpr2(DefOf(s->dst), 1);
                if (s->src && HAS_DEF(s->src))
                    OptExpr2(DefOf(s->src), 1);
            }
        }
        UnlinkTuple(t);
        for (s = t->dst; s; s = s->next)
            if (IS_MEM(s))
                s->operandFlags |= 0x8000;
        // Address-only leaves leave the operand list.
        if (t->src) {
            Tuple *prev = 0;
            for (s = t->src; s; s = next) {
                next = s->next;
                if (IS_MEM(s))
                    s->operandFlags |= 0x8000;
                if (IS_LEAF(s) && (s->operandFlags & 0x80)) {
                    prev->next = next;
                    s->next = 0;
                } else {
                    prev = s;
                }
            }
        }
        for (s = t->dst; s; s = next) {
            next = s->next;
            if (IS_MEM(s) && s->src && HAS_DEF(s->src)) {
                Tuple *base = OptExpr2(DefOf(s->src), 1);
                if (base->opcode == OPASSIGN || base->opcode == OPLOAD) {
                    Tuple *leaf = OptZapDummyAssign(s, 0);
                    if (leaf != s)
                        Tuple::ReplaceDst(t, s, leaf);
                }
            }
        }
        t = OptPureExpr(t, address);
        if (t->opcode == OPPAREN && t->type.bits == g_103e81f0.bits && !tls_0.field_123f4)
            t = OptPopParenConvert(t);
    }

    Tuple *r = OptRebuildTuples(OptLeftWeightTree(t));
    if (IS_LEAF(r)) {
        // The tree came back as a temporary: its use takes the leaf's register and the leaf goes.
        Tuple *leaf = r;
        r = DefOf(leaf);
        Tuple *use = 0;
        Tuple::FindUse(r, &use);
        use->reg = leaf->reg;
        Tuple::Free(leaf);
    }
    return r;
}
