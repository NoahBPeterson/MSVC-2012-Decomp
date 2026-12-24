#include "accessors.h"
CHECKED_READ(tuple)
CHECKED_READ(factor)
CHECKED_READ(constant)

// Separable (SIV) dependence test for two subscripts: compares their term chains and derives the
// loop-invariant values and strides. vect_dd.obj.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    char field_d[3];
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    int field_1c;                  // 0x1c
    char field_20[8];
    __int64 value;                 // 0x28
    static __int64 FixIval(__int64, TupleType);
};
struct Term {
    int field_0;                   // 0x00
    Tuple *tuple;                  // 0x04
    Tuple *constant;               // 0x08
    Tuple *field_c;                // 0x0c
    Tuple *factor;                 // 0x10
    Tuple *symbol;                 // 0x14
    short field_18;                // 0x18
    signed char negated;           // 0x1a
};
struct Subscript {
    Subscript *next;               // 0x00
    Term *terms;                   // 0x04
};
class DataDependence {
    static Tuple *DD_DeriveDoLoopStrideFromIv(Tuple *);
    static bool DD_IsSIV(Subscript *, Subscript *, int *, Tuple **, int *, Tuple **, int *,
                         Tuple **, int *, Tuple **, int *, bool *);
};

// @ 0x100ed650 forced 0,1,2,3,4,6,7,8,10,12,14,16,18,19,20,22,24,26,28,30,32,33,34,36,37,39,40,42,25,35,5,41,27,15,13,31~,38~,23,11,17,29/9,21; reg constant1#1 ecx; reg constant1#2 edx; reg constant2 ecx
bool __fastcall DataDependence::DD_IsSIV(Subscript *first, Subscript *second,
    int *factor1, Tuple **symbol1, int *constant1, Tuple **addend1,
    int *factor2, Tuple **symbol2, int *constant2, Tuple **addend2,
    int *stride, bool *differentLoops)
{
    Term *t1 = first->terms;
    Term *t2 = second->terms;
    *differentLoops = false;
    if (t1->field_0 || t2->field_0)
        return false;
    Tuple *iv = t1->tuple;
    if (iv && Read_tuple(t2) && iv->prev != Read_tuple(t2)->prev) {
        *differentLoops = true;
        return false;
    }
    *constant1 = 0;
    *factor1 = 0;
    *symbol1 = 0;
    *addend1 = 0;
    if (iv)
        *factor1 = 1;
    if (Read_factor(t1)) {
        __int64 value = Tuple::FixIval(Read_factor(t1)->value, Read_factor(t1)->type);
        *factor1 = (int)value;
    }
    if (t1->negated == -1)
        *factor1 = -*factor1;
    if (Read_constant(t1)) {
        __int64 value = Tuple::FixIval(Read_constant(t1)->value, Read_constant(t1)->type);
        *constant1 = (int)value;
    }
    if (t1->field_c)
        *addend1 = t1->field_c;
    if (t1->symbol)
        *symbol1 = t1->symbol;
    *constant2 = 0;
    *factor2 = 0;
    *symbol2 = 0;
    *addend2 = 0;
    if (Read_tuple(t2))
        *factor2 = 1;
    if (Read_factor(t2)) {
        __int64 value = Tuple::FixIval(Read_factor(t2)->value, Read_factor(t2)->type);
        *factor2 = (int)value;
    }
    if (t2->negated == -1)
        *factor2 = -*factor2;
    if (Read_constant(t2)) {
        __int64 value = Tuple::FixIval(Read_constant(t2)->value, Read_constant(t2)->type);
        *constant2 = (int)value;
    }
    if (t2->field_c)
        *addend2 = t2->field_c;
    if (t2->symbol)
        *symbol2 = t2->symbol;
    Tuple *step = 0;
    if (Read_tuple(t1))
        step = DD_DeriveDoLoopStrideFromIv(Read_tuple(t1));
    else if (t2->tuple)
        step = DD_DeriveDoLoopStrideFromIv(t2->tuple);
    __int64 value = Tuple::FixIval(step->value, step->type);
    *stride = (int)value;
    int f1 = *factor1;
    bool zero = f1 == 0 || *factor2 == 0;
    int f2 = *factor2;
    bool same = f1 == f2;
    bool opposite = f1 == -f2;
    __assume(opposite != 2); // keeps both comparisons before the tests
    int result = 0;
    if (zero || same || opposite)
        result = 1;
    return *(bool *)&result;
}
