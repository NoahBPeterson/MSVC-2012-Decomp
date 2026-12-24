// DD_Test_SIV (vect_dd.obj): single-index-variable dependence test.
#include <stdlib.h>

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;            // 0x0c
    char field_d[3];
    TupleType type;                // 0x10
    char field_14[0x14];
    __int64 value;                 // 0x28
    char field_30[0xc];
    void *field_3c;                // 0x3c
    static __int64 FixIval(__int64, TupleType);
};
struct VectInfo {
    Tuple *lowerBound;
    Tuple *upperBound;
};
struct Subscript;
#pragma intrinsic(abs)

// Two-bit relations for each loop level: 1 for <, 2 for >, 3 for =.
struct DVLIST {
    int count;
    unsigned *directions;
};

class DataDependence {
    static bool DD_Test_SIV(int, int, Tuple **const, Subscript *, Subscript *, int, int, Tuple *,
                            int, int, Tuple *, int, DVLIST *, int *, bool *);
    static Tuple *DD_SeperableAdjacentLoopForBounds(Subscript *, Subscript *);
    static void DD_SetSepDirection(int, DVLIST *, int);
};

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline VectInfo *loopInfo(Tuple *loop) { __assume(loop != 0); return (VectInfo *)loop->field_3c; }
static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
// volatile: the original loads the record again for the bound it reads.
static __forceinline VectInfo *reloadInfo(Tuple *loop) { return *(VectInfo *volatile *)&loop->field_3c; }
static __forceinline Tuple *upperBound(VectInfo *info) { __assume(info != 0); return info->upperBound; }
static __forceinline Tuple *upperAgain(Tuple *loop, VectInfo *&info) { info = reloadInfo(loop); return info->upperBound; }
static __forceinline Tuple *lowerBound(VectInfo *info) { __assume(info != 0); return info->lowerBound; }
static __forceinline __int64 constantValue(Tuple *t) { __assume(t != 0); return t->value; }

// The original writes the vector to its own place once more.
#define SET_DIRECTION(vector, level, direction) \
    (vector = ((vector) &= ~(3u << 2 * (level)), (vector) |= (unsigned)(direction) << 2 * (level)))

// @ 0x100ed970 forced 0,2,3,4,5,6,7,8,12,13,33,14,15,24,26,30,31,32,9,16,17,18,19,20,21,22,23,29,25,27,28/1,10,11; order 18 9 < 6; prio known last; slot lower 8; slot loop 12; slot upper 16
bool DataDependence::DD_Test_SIV(int level, int common, Tuple **const loops,
    Subscript *first, Subscript *second, int factor1, int constant1, Tuple *, int factor2, int constant2,
    Tuple *, int, DVLIST *list, int *distance, bool *known)
{
    *known = false;
    Tuple *loop;
    if (level > common)
        loop = DD_SeperableAdjacentLoopForBounds(first, second);
    else
        loop = loops[level];
    int lower = (int)0x80000000;
    int upper = 0x7fffffff;
    VectInfo *info = loopInfo(loop);
    if (kindMask(kindOf(upperBound(info)))) {
        __int64 value = Tuple::FixIval(constantValue(upperAgain(loop, info)), lowerBound(info)->type);
        upper = (int)value;
    }
    if (kindMask(kindOf(*(Tuple *volatile *)&info->lowerBound))) {
        __int64 value = Tuple::FixIval(constantValue(lowerBound(reloadInfo(loop))), lowerBound(info)->type);
        lower = (int)value;
    }
    if (factor1 == factor2) {
        int d = (constant1 - constant2) / factor1;
        if (abs(d) <= upper - lower || lower == (int)0x80000000 || upper == 0x7fffffff) {
            *distance = d;
            *known = true;
            DD_SetSepDirection(d, list, level);
            return true;
        }
        *distance = d;
        *known = false;
        return false;
    }
    if (factor1 == 0 || factor2 == 0) {
        int d;
        if (factor1 == 0)
            d = (constant1 - constant2) / factor2;
        else
            d = (constant2 - constant1) / factor1;
        if (lower <= d && d <= upper) {
            *distance = d;
            list->count += 2;
            *known = true;
            SET_DIRECTION(list->directions[0], level, 3);
            SET_DIRECTION(list->directions[1], level, 1);
            SET_DIRECTION(list->directions[2], level, 2);
            return true;
        }
        *distance = d;
        *known = false;
        return false;
    }
    int difference = constant2 - constant1;
    int d = difference / (2 * factor1);
    bool divides = difference % factor1 == 0;
    bool inside = lower <= d && d <= upper;
    if (!divides || !inside)
        return false;
    *distance = 2 * d;
    *known = true;
    SET_DIRECTION(list->directions[0], level, 3);
    if (d != upper && d != lower) {
        list->count += 2;
        SET_DIRECTION(list->directions[1], level, 1);
        SET_DIRECTION(list->directions[2], level, 2);
    }
    return true;
}
