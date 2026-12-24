// Build the coefficient list of a trapezoidal bound expression.
#include "accessors.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
CHECKED_READ(prev)
CHECKED_READ(kind)
CHECKED_READ(definition)

struct tagSYM;
struct VectInfo;
enum tagMEMPOOL { DefaultPool = 0, DependencePool = 0x21 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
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

static __forceinline int hasSymbol(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *definition(Tuple *t) { return hasSymbol(Read_kind(t)) ? Read_definition(t->sym) : 0; }

// The original loads the links again for each test, and the kind before it compares.
static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; _ReadWriteBarrier(); return kind; }

static __forceinline bool isIV(Tuple *t)
{
    if (!hasSymbol(Read_kind(t)))
        return false;
    if (definition(t))
        return false;
    Tuple *link = t->prev;
    if (!link)
        return false;
    if (!Read_prev(link))
        return false;
    if (kindOf(Read_prev(link)) != 0x1f)
        return false;
    if (link == Read_prev(link)->loopInfo->iv)
        return true;
    return false;
}

static __forceinline int signOf(unsigned char negative) { return (negative == 0) - 1; }
// The original compares the sign in its stack slot here, although it has it in a register elsewhere.
static __forceinline int isSet(unsigned char volatile *flag) { return *flag != 0; }
static __forceinline TupleType typeOf(Tuple *t) { return t->type; }

static __forceinline Coefficient *prepend(Coefficient **head)
{
    Coefficient *node = (Coefficient *)getmem(DependencePool, sizeof(Coefficient));
    node->next = *head;
    *head = node;
    return node;
}

// @ 0x10165ce0 open 91% regalloc: the original aligns the frame, keeps the sign in bl and in a slot, and adds the 64-bit constant in memory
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
        node->negative = signOf(negative);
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
        if (hasSymbol(kind) && Read_definition(src->sym)) {
            if (!DD_TrapezoidalAnalysisBuildCoefficients(Read_definition(src->sym), negative, base, head))
                return 0;
            continue;
        }
        bool induction = isIV(src);
        _ReadWriteBarrier();
        bool integer = kind == 7;
        if (induction) {
            Coefficient *node = prepend(head);
            node->iv = Tuple::Copy(src, DefaultPool);
            node->negative = signOf(negative);
        } else if (integer) {
            // Fold constant operands modulo 2^64 and retain the type of the first constant.
            TupleType type;
            unsigned __int64 value;
            if (base->constant) {
                type = typeOf(base->constant);
                value = base->constant->value;
            } else {
                type = typeOf(src);
                value = 0;
            }
            if (negative)
                value -= src->value;
            else
                value += src->value;
            base->constant = Tuple::MakeIntConst(type, (__int64)value);
        } else {
                        if (base->expression) {
                unsigned long opcode = 0x52c + isSet(&negative);
                Tuple *left = Tuple::UseLeaf(base->expression->dst);
                Tuple *expr = Tuple::MakeTmpBinary(opcode, src->type, left, Tuple::Copy(src, DefaultPool), 0, 0);
                Tuple::InsertListAfter(base->expression, expr, 0);
                base->expression = expr;
            } else {
                unsigned long opcode = 0x52c + isSet(&negative);
                base->expression = Tuple::MakeTmpBinary(opcode, src->type, Tuple::MakeIntConst(src->type, 0),
                                                        Tuple::Copy(src, DefaultPool), 0, 0);
            }
        }
    }
    return 1;
}
