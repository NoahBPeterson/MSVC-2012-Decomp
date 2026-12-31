#include "tuple.h"
struct Term {
    char field_0[8];
    Tuple *constant;
    int field_c;
    int field_10;
    int field_14;
    char field_18[2];
    char field_1a;
};
struct Subscript {
    Subscript *next;
    Term *term;
};
class DataDependence {
    static bool DD_Test_ZIV(Tuple **const nest, Subscript *a, Subscript *b);
};

// Dependence test for two subscripts without a loop variable: false when both are constants and differ.
// @ 0x100ed580 forced 0,1,2,3,4,5,6,7,8,10,9
bool DataDependence::DD_Test_ZIV(Tuple **const, Subscript *a, Subscript *b)
{
    Term *x = a->term;
    Term *y = b->term;
    if (x->field_c || y->field_c || x->field_14 || y->field_14 || x->field_1a || y->field_1a)
        return true;
    if (x->constant->value == y->constant->value)
        return true;
    return false;
}
