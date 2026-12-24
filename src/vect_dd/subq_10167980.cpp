// build: ltcg
// @ 0x10167980 open 91% layout: the second kind test and the duplicate operand exits have different branch placement
// vect_dd.obj: DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand.
// Walks the operands of a loop-bound expression and fills the coefficient record.
#include "accessors.h"

CHECKED_READ(prev)
CHECKED_READ(kind)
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
    unsigned char field_18, field_19, field_1a, field_1b;
};

class DataDependence {
    static unsigned char __fastcall DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
        Tuple *, unsigned char, Coefficient *);
};

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1u << (kind & 31)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *Definition(Tuple *operand)
{
    if (KindMask(Read_kind(operand)))
        return Read_definition(operand->sym);
    return 0;
}

static __forceinline bool InductionVariable(Tuple *operand)
{
    if (KindMask(Read_kind(operand))) {
        if (!Definition(operand)) {
            Tuple *link = operand->prev;
            if (link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f)
                return ((VectInfo *)Read_prev(link)->field_3c)->iv == link;
        }
    }
    return false;
}

unsigned char __fastcall DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
    Tuple *t, unsigned char which, Coefficient *coeff)
{
    if (t->opcode != 0x52e && t->opcode != 0x516)
        return 0;
    if (t->opcode == 0x516)
        coeff->field_1a = coeff->field_1a == 0xff ? 0 : 0xff;

    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (KindMask(kind) && Read_definition(src->sym)) {
            if (!DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(Read_definition(src->sym), which, coeff))
                return 0;
            continue;
        }
        // Store each kind once. A second operand of the same kind fails the test.
        bool isIV = InductionVariable(src);
        bool isConstant = kind == 7;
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
