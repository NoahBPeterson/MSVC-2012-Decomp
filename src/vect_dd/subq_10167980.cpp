// build: ltcg
// @ 0x10167980 forced 0,1,2,3,4,5,12,13,14,23,15,25,29,30,34,32,6,7,33,11,9,26,27,28,35,10~,19,20,21,22,36,37,24,8/18,38,39,16,17,31; frame align pad; counts entry=1000 bi@17.0=0:0:0 fill; speed off; cse L17#14 off; cse L17#11 off
// vect_dd.obj: DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand.
// Walks the operands of a loop-bound expression and fills the coefficient record.
#include "accessors.h"

CHECKED_READ(prev)
CHECKED_READ(definition)

enum tagMEMPOOL { DefaultPool = 0 };
class Tuple;
struct tagSYM;
struct VectInfo;
struct Coefficient;

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    Tuple *prev;                // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;
    int field_3c;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[0xe];
    Tuple *definition;          // 0x18
};

struct VectInfo {
    Tuple *lowerBound;          // 0x00
    Tuple *upperBound;          // 0x04
    char field_8[0x18];
    Tuple *iv;                  // 0x20
};

struct Coefficient {
    Coefficient *next;          // 0x00
    Tuple *iv;                  // 0x04
    int field_8;                // 0x08
    int field_c;                // 0x0c
    Tuple *constant;            // 0x10
    Tuple *variable;            // 0x14
    unsigned char field_18, field_19;
    signed char field_1a;       // 0x1a: -1 when the coefficient is negated
    unsigned char field_1b;
};

class DataDependence {
    static unsigned char __fastcall DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
        Tuple *, unsigned char, Coefficient *);
};

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The assertion after the read keeps the load apart from the test.
static __forceinline unsigned char Read_kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsConstant(unsigned char kind)
{
    int constant = kind == 7;
    return constant;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    return KindMask(Read_kind(operand)) && Read_definition(operand->sym);
}

static __forceinline bool InductionVariable(Tuple *operand)
{
    if (KindMask(Read_kind(operand))) {
        if (!HasDefinition(operand)) {
            Tuple *link = operand->prev;
            if (link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f
                && link == ((VectInfo *)Read_prev(link)->field_3c)->iv)
                return true;
        }
    }
    return false;
}

unsigned char __fastcall DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
    Tuple *t, unsigned char which, Coefficient *coeff)
{
    if (t->opcode != 0x52e && t->opcode != 0x516)
        return 0;
    if (t->opcode == 0x516) {
        int sign = coeff->field_1a == -1 ? 0 : -1;
        coeff->field_1a = sign;
    }

    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (KindMask(kind) && Read_definition(src->sym)) {
            if (!DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(Read_definition(src->sym), which, coeff))
                return 0;
            continue;
        }
        // Store each kind once. A second operand of the same kind fails the test.
        bool isIV = InductionVariable(src);
        unsigned char isConstant = IsConstant(kind);
        bool isVariable = !isIV && kind == 2;
        if (isIV && !coeff->iv)
            coeff->iv = Tuple::Copy(src, DefaultPool);
        else if (isConstant && !coeff->constant)
            coeff->constant = Tuple::Copy(src, DefaultPool);
        else if (isVariable && !coeff->variable)
            coeff->variable = Tuple::Copy(src, DefaultPool);
        else
            return 0;
    }
    return 1;
}
