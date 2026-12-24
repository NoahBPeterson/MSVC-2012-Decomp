// build: ltcg /Ob1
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
        unsigned key;
    };
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
};

// fmath.obj's comparison (0x1014e140), here so that the link passes its arguments in registers. Ending in two returns,
// it leaves ecx alone as the original does, and the callers then drop the pushed argument with `add esp, 4`.
// mask: 1 equal, 2 greater, 4 less.
extern "C" int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// Reads the constant's integer. The assertion keeps the read a value of its own (docs/codegen.md): the original loads
// both halves before it compares.
static __forceinline __int64 IntegerOf(const tagWPACONSTINFO *info)
{
    __int64 integer = info->integer;
    __assume(info != 0);
    return integer;
}

// Its masks 5 and 3 also keep the link from folding the constant mask 1 into _FMcompare.
// @ 0x1012de20 forced 0,13,17,18,19,20,21,22,23,8,2,3/14,15,24,16,1,4,5,6,7,9,10,11,12; speed off; counts entry=1000 fill L3#1=99/1
unsigned char WpaConstInRange(tagWPACONSTINFO value, tagWPARANGEDESC *range)
{
    unsigned char result = 1;
    if (range->low.kind == 1) {
        if (range->flags == 2) {
            result = value.integer != IntegerOf(&range->high);
        } else if (range->low.integer > value.integer || range->high.integer < value.integer)
            return 0;
        return result;
    }
    if (range->low.kind != 2)
        return 0;
    if (!_FMcompare(5, range->low.real, value.real))
        return 0;
    s_realt *bound = range->high.real;
    if (!_FMcompare(3, bound, value.real))
        return 0;
    switch (range->flags) {
    case 2:
        return 0;
    case 3:
    case 4:
        if (range->flags == 4 || range->flags == 6)
            bound = range->low.real;
        return !_FMcompare(1, value.real, bound);
    }
    return result;
}

// @ 0x10079780 forced 0,1,2,3,4,5,6,8,9/7; frame align pad
int WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b)
{
    if (a->kind != b->kind)
        return 0;
    if (a->kind == 1)
        return a->integer == b->integer;
    if (a->kind == 2)
        return _FMcompare(1, a->real, b->real);
    return a->key == b->key;
}
