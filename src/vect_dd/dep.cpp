// Data-dependence tests.
#include "tuple.h"

struct Subscript {
    int field_0;
    Subscript *field_4;
    int field_8, field_c, field_10, field_14;
    Subscript *field_18;
};

class DataDependence {
    static Tuple *__fastcall DD_SeperableAdjacentLoopForBounds(Subscript *, Subscript *);
};

// @ 0x101eb400 exact
Tuple *__fastcall DataDependence::DD_SeperableAdjacentLoopForBounds(Subscript *s1, Subscript *s2)
{
    Subscript *r = 0;
    Subscript *second = s2->field_4;
    Subscript *n = s1->field_4->field_4;
    if (n)
        r = n->field_18->field_18;
    Subscript *m = second->field_4;
    if (m)
        r = m->field_18->field_18;
    return (Tuple *)r;
}
