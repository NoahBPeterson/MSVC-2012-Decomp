// build: ltcg /Ob1
#include "tuple.h"
struct s_realt {
    double value;
    short field_8, precision;
};
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
};

// fmath.obj's comparison (0x1014e140), here as in constant_equality.cpp: the link sees that it leaves ecx alone.
// mask: 1 equal, 2 greater, 4 less.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// A caller with another mask, as the other objects have, so that the link does not fold the mask 1 into _FMcompare.
int RealLess(const s_realt *a, const s_realt *b)
{
    return _FMcompare(4, a, b);
}

// @ 0x1012dd90 forced 0,1,2,12,13,3,4,5,10,11/6,7,8,9; frame align pad
unsigned char WpaEqualCondition(tagWPARANGEDESC *range, Tuple *low, Tuple *high, unsigned char flags)
{
    if (range->low.kind == 1)
        return range->low.integer == low->integer && range->high.integer == high->integer && range->flags == flags;
    if (range->low.kind == 2) {
        if (!_FMcompare(1, range->low.real, (s_realt *)low->real) || !_FMcompare(1, range->high.real, (s_realt *)high->real))
            return 0;
        if (range->flags == flags)
            return 1;
    }
    return 0;
}

// @ 0x1019cf70 forced 0,1,2,12,13,3,4,5,6/7,8,9,10,11
unsigned char WpaEqualConditionConst(tagWPARANGEDESC *range, tagWPACONSTINFO low, tagWPACONSTINFO high, unsigned char flags)
{
    if (range->low.kind == 1)
        return range->low.integer == low.integer && range->high.integer == high.integer && range->flags == flags;
    if (range->low.kind == 2) {
        if (!_FMcompare(1, range->low.real, low.real) || !_FMcompare(1, range->high.real, high.real))
            return 0;
        if (range->flags == flags)
            return 1;
    }
    return 0;
}
