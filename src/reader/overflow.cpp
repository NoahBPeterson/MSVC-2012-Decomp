// The front end's check of `new T[n]` for overflow: a size that overflows becomes -1, so that the allocation fails.

struct tagNODE;
class Tuple;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

enum { TYPE_INT = 1, TYPE_UINT = 2, TYPE_LAST_INTEGER = 4 };
class TupleType {
public:
    unsigned bits;                                   // bits 0..11: the size in bytes, 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definer;                                  // +0x18
};
enum { KIND_SYM = 1, KIND_REG = 2, KIND_LAST_LEAF = 11 };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;                            // +8
    unsigned char kind;                              // +0xc
    char field_d[3];
    TupleType type;                                  // +0x10
    char field_14[8];
    unsigned field_1c_0 : 14;
    unsigned field_1c_14 : 4;
    unsigned field_1c_18 : 14;
    char field_20[4];
    tagSYM *sym;                                     // +0x24
    union {
        unsigned __int64 ival;                       // +0x28
        struct {
            char field_28[8];
            Tuple *src;                              // +0x30
            Tuple *dst;                              // +0x34
        };
    };

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static __int64 FixIval(__int64 value, TupleType type);
    static void Free(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    char field_c[0xc];
    tagTUPSTACK *postlist;                           // +0x18
};
enum { OP_MAX = 0x510, OP_CONVERT = 0x514, OP_MUL = 0x52e, OP_UGT = 0x53d };

unsigned long MapOpcode(unsigned long opcode);
void RdrBinaryOp(tagTUPSTACK **stack, unsigned long opcode, int);
void RdrQuestionOp(tagTUPSTACK **stack, Tuple *, tagNODE *, int);
Tuple *RdrTupStackPop(tagTUPSTACK **stack);
void RdrTupStackPush(tagTUPSTACK **stack, Tuple *t);

#include "accessors.h"
CHECKED_READ(definer)
CHECKED_READ(src)

// The assertion stands between the test's mask and its use, which keeps them two instructions as in the original.
static __forceinline int IsLeaf(Tuple *t)
{
    int set = (1 << t->kind) & (((1 << KIND_LAST_LEAF) - 1) << 1);
    __assume(t != 0);
    return set;
}
static __forceinline int IsSymOrReg(Tuple *t)
{
    int set = (1 << t->kind) & (1 << KIND_SYM | 1 << KIND_REG);
    __assume(t != 0);
    return set;
}

static __forceinline int IsInteger(Tuple *t)
{
    __assume(t != 0); // Each of these reads the type anew, as in the original.
    int set = (1 << ((t->type.bits >> 12) & 0x1f)) & (((1 << TYPE_LAST_INTEGER) - 1) << 1);
    __assume(t != 0);
    return set;
}
static __forceinline int IsUnsigned(Tuple *t)
{
    __assume(t != 0);
    return (t->type.bits & 0x1f000) == TYPE_UINT << 12;
}
static __forceinline unsigned short SizeOf(Tuple *t)
{
    __assume(t != 0);
    return t->type.Size();
}

// For a symbol that is known to have one. The assertion on the value is invented; it keeps the symbol's register.
static __forceinline Tuple *DefinerOf(tagSYM *sym)
{
    Tuple *definer = sym->definer;
    __assume(definer != 0);
    return definer;
}

static __forceinline void SwapTopTwo(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}

// @ 0x101e2100 exact
void RdrOverflowcheck(tagTUPSTACK **stack)
{
    Tuple *failed = RdrTupStackPop(stack);
    TupleType type = failed->type;
    Tuple *instr = (*stack)->tail;
    if (IsLeaf(instr)) {
        Tuple::Free(failed);
        return;
    }
    unsigned long opcode = instr->opcode;
    Tuple *value = instr->src;
    Tuple *amount = value->next;
    if (IsSymOrReg(value) && Read_definer(value->sym) && DefinerOf(value->sym)->opcode == OP_CONVERT) {
        Tuple *def = DefinerOf(value->sym);
        if (IsInteger(Read_src(def)) && IsUnsigned(Read_src(def)) && SizeOf(Read_src(def)) < type.Size() &&
            amount->ival < 1ui64 << ((type.Size() - SizeOf(Read_src(def))) * 8)) {
            Tuple::Free(failed);
            return;
        }
    }
    Tuple::UnlinkSrc(instr, amount);
    instr->opcode = MapOpcode(OP_MAX);
    Tuple *count = Tuple::MakeTmpVar(type);
    Tuple::ReplaceDst(instr, instr->dst, count);
    unsigned __int64 limit = Tuple::FixIval(-1, type);
    if (opcode == OP_MUL)
        limit /= amount->ival;
    else
        limit -= amount->ival;
    RdrTupStackPush(stack, Tuple::Copy(count, MEMPOOL_DEFAULT));
    SwapTopTwo(stack);
    RdrTupStackPush(stack, Tuple::MakeIntConst(type, limit));
    RdrBinaryOp(stack, OP_UGT, 0);
    (*stack)->tail->dst->field_1c_14 = 4;
    tagTUPSTACK *postlist = (*stack)->postlist;
    (*stack)->postlist = 0;
    SwapTopTwo(stack);
    RdrTupStackPush(stack, amount);
    RdrBinaryOp(stack, opcode, 0);
    RdrTupStackPush(stack, failed);
    RdrQuestionOp(stack, 0, 0, 0);
    (*stack)->postlist = postlist;
}
