// build: ltcg
// Build the coefficient list of a trapezoidal bound expression.
#include "accessors.h"

CHECKED_READ(prev)
CHECKED_READ(value)
CHECKED_READ(definition)

struct tagSYM;
struct VectInfo;
enum tagMEMPOOL { DefaultPool = 0, DependencePool = 0x21 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &rhs) : bits(rhs.bits) {}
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
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *),
                                Tuple *);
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
    unsigned char field_18, field_19;
    signed char sign;
    unsigned char field_1b;
};

class DataDependence {
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficients(Tuple *, unsigned char, Coefficient *, Coefficient **);
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(Tuple *, unsigned char, Coefficient *);
};

char *getmem(unsigned pool, unsigned size);

// The matched body of src/tuple/insert_ranges.cpp. The link sees here that the call leaves edx alone, and keeps the new
// expression there.
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}

// Stands for the other callers, which pass a tail: without one the link drops that argument.
void InsertRangeAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple::InsertListAfter(where, list, tail);
}

// Read through a reference that is known not to be null: c2 then loads the member again at each use.
static __forceinline Tuple *PrevOf(Tuple *t)
{
    auto &prev = t->prev;
    __assume(&prev != 0);
    return prev;
}

// The mask is returned by value (docs/codegen.md, Loops and conditions).
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Returned by value: c2 then loads the byte instead of comparing it in memory. The mask tests need it as well.
static __forceinline unsigned char KindOf(Tuple *t)
{
    return t->kind;
}

// The assertion keeps the result a value of its own, which the caller tests again.
static __forceinline int IsConstant(Tuple *t)
{
    int constant = t->kind == 7;
    __assume(t != 0);
    return constant;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    return KindMask(KindOf(operand)) && operand->sym->definition != 0;
}

static __forceinline bool InductionVariable(Tuple *operand)
{
    if (KindMask(KindOf(operand))) {
        if (!HasDefinition(operand)) {
            Tuple *link = operand->prev;
            if (link && PrevOf(link) && KindOf(PrevOf(link)) == 0x1f
                && link == PrevOf(link)->loopInfo->iv)
                return true;
        }
    }
    return false;
}

static __forceinline Coefficient *prepend(Coefficient **head)
{
    Coefficient *node = (Coefficient *)getmem(DependencePool, sizeof(Coefficient));
    node->next = *head;
    *head = node;
    return node;
}

// @ 0x10165ce0 forced 0,1,5,6,7,8,12,13,14,17,20,21,22,34,35,36,37,48,49,53,55,23,24,38,44,45,46,26,33,27,28,32,9,3,4,2,10,15,16,39,50,41,51,43,56,42,29,31,40,52,54,25,30,47,11,18,19; counts entry=100000 fill bi@1.0=0:0:0 L7#1=99/1 L9#1=1/99 L9#2=1/9 L19#1=1/99; frame align on; speed off; reg _t$1 esi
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
        node->sign = negative ? -1 : 0;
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

        if (HasDefinition(src)) {
            if (!DD_TrapezoidalAnalysisBuildCoefficients(Read_definition(src->sym), negative, base, head))
                return 0;
            continue;
        }
        bool induction = InductionVariable(src);
        unsigned char integer = IsConstant(src);
        if (induction) {
            Coefficient *node = prepend(head);
            node->iv = Tuple::Copy(src, DefaultPool);
            node->sign = negative ? -1 : 0;
        } else if (integer) {
            // Fold constant operands modulo 2^64 and retain the type of the first constant.
            TupleType type;
            __int64 value;
            if (base->constant) {
                type = base->constant->type;
                value = base->constant->value;
            } else {
                type = src->type;
                value = 0;
            }
            base->constant = Tuple::MakeIntConst(type, negative ? value - Read_value(src) : value + Read_value(src));
        } else if (!base->expression) {     // asked in this order: it decides which pushed zeros share a register
            unsigned long opcode = negative ? 0x52d : 0x52c;
            base->expression = Tuple::MakeTmpBinary(opcode, src->type, Tuple::MakeIntConst(src->type, 0),
                                                    Tuple::Copy(src, DefaultPool), 0, 0);
        } else {
            unsigned long opcode = negative ? 0x52d : 0x52c;
            Tuple *left = Tuple::UseLeaf(base->expression->dst);
            Tuple *expr = Tuple::MakeTmpBinary(opcode, src->type, left, Tuple::Copy(src, DefaultPool), 0, 0);
            Tuple::InsertListAfter(base->expression, expr, 0);
            base->expression = expr;
        }
    }
    return 1;
}
