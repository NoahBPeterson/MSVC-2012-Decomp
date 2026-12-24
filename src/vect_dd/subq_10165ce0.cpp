// Build the coefficient list of a trapezoidal bound expression.
#include "accessors.h"
CHECKED_READ(prev)
CHECKED_READ(kind)
CHECKED_READ(definition)

struct tagSYM;
struct VectInfo;
enum tagMEMPOOL { DefaultPool = 0, DependencePool = 0x21 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &rhs) : bits(rhs.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    int field_14;
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    VectInfo *loopInfo;

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};

struct VectInfo {
    char field_0[0x20];
    Tuple *iv;
};

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Tuple *constant;
    Tuple *expression;
    Tuple *factor;
    Tuple *variable;
    unsigned char field_18, field_19, negative, field_1b;
};

class DataDependence {
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficients(Tuple *, unsigned char, Coefficient *, Coefficient **);
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(Tuple *, unsigned char, Coefficient *);
};

char *getmem(unsigned pool, unsigned size);

static __forceinline int registerKind(unsigned char kind)
{
    // Keep the zero case separate so the compiler emits the repeated mask tests.
    int mask = (1u << (kind & 31)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *definition(Tuple *operand)
{
    return registerKind(Read_kind(operand)) ? Read_definition(operand->sym) : 0;
}

static __forceinline bool isIV(Tuple *operand)
{
    // Independently check the register and its definition before following the loop link.
    if (!registerKind(Read_kind(operand)))
        return false;
    if (definition(operand))
        return false;
    Tuple *link = operand->prev;
    return link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f &&
           Read_prev(link)->loopInfo->iv == link;
}

static __forceinline Coefficient *prepend(Coefficient **head)
{
    Coefficient *node = (Coefficient *)getmem(DependencePool, sizeof(Coefficient));
    node->next = *head;
    *head = node;
    return node;
}

// @ 0x10165ce0 open 87% regalloc: sign state and the 64-bit accumulator have different lifetimes
unsigned char DataDependence::DD_TrapezoidalAnalysisBuildCoefficients(
    Tuple *t, unsigned char negative, Coefficient *base, Coefficient **head)
{
    while (t->opcode == 0x510) {
        if (!Read_prev(t->src))
            return 0;
        t = Read_prev(t->src)->prev;
    }
    if (t->opcode == 0x514)
        return 0;
    if (t->opcode != 0x516 && (t->opcode <= 0x52b || t->opcode > 0x52e))
        return 0;
    if (t->opcode == 0x52e) {
        Coefficient *node = prepend(head);
        node->negative = negative ? 0xff : 0;
        return DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(t, negative, node) && node->iv;
    }

    // Negation flips the first term. Subtraction flips the sign at the second.
    int position = 0;
    for (Tuple *src = t->src; src; src = src->next) {
        ++position;
        if (t->opcode == 0x52d && position == 2)
            negative = !negative;
        if (t->opcode == 0x516 && position == 1)
            negative = !negative;

        unsigned char kind = src->kind;
        if (registerKind(kind) && Read_definition(src->sym)) {
            if (!DD_TrapezoidalAnalysisBuildCoefficients(Read_definition(src->sym), negative, base, head))
                return 0;
            continue;
        }
        bool induction = isIV(src);
        bool integer = kind == 7;
        if (induction) {
            Coefficient *node = prepend(head);
            node->iv = Tuple::Copy(src, DefaultPool);
            node->negative = negative ? 0xff : 0;
        } else if (integer) {
            Tuple *prior = base->constant;
            TupleType type = prior ? prior->type : src->type;
            // Fold constant operands modulo 2^64 and retain the type of the first constant.
            unsigned __int64 value = prior ? prior->value : 0;
            if (negative)
                value -= src->value;
            else
                value += src->value;
            base->constant = Tuple::MakeIntConst(type, (__int64)value);
        } else {
            unsigned long opcode = negative ? 0x52d : 0x52c;
            if (base->expression) {
                Tuple *left = Tuple::UseLeaf(base->expression->dst);
                Tuple *expr = Tuple::MakeTmpBinary(opcode, src->type, left, Tuple::Copy(src, DefaultPool), 0, 0);
                Tuple::InsertListAfter(base->expression, expr, 0);
                base->expression = expr;
            } else {
                base->expression = Tuple::MakeTmpBinary(opcode, src->type, Tuple::MakeIntConst(src->type, 0),
                                                        Tuple::Copy(src, DefaultPool), 0, 0);
            }
        }
    }
    return 1;
}
