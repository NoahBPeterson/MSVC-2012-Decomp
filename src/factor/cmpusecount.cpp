#include "tuple.h"

struct FactorInfo {
    char field_0[8];
    int uses;
    int cost;
};
Tuple *FactGetFactor(Tuple *t);

// Sorts factors by what they save, the largest first. Both products use the cost of the first.
// @ 0x100aec00 forced 0,2,3,1
int FactCmpUseCount(Tuple *a, Tuple *b)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    int first = (((FactorInfo *)x->field_14)->uses - 1) * ((FactorInfo *)x->field_14)->cost;
    int second = (((FactorInfo *)y->field_14)->uses - 1) * ((FactorInfo *)x->field_14)->cost;
    if (first > second)
        return -1;
    return first != second;
}
