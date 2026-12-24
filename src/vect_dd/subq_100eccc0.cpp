// build: ltcg
// The vectoriser's separable dependence test: dispatches to the ZIV/SIV/Symbolic/MIV tests.
#include "vect.h"

struct tagDDReference;
struct DVLIST {
    int count;
    unsigned *directions;
};

class DataDependence {
    static bool DD_IsZIV(Subscript *a, Subscript *b);
    static bool DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *loops[]);
    static bool DD_Test_ZIV(Tuple **const nest, Subscript *a, Subscript *b);
    // noalias: it writes only through its pointer arguments. That leaves the home of `tup` free for symbol2.
    __declspec(noalias) static bool DD_IsSIV(Subscript *, Subscript *, int *, Tuple **, int *, Tuple **, int *, Tuple **,
                         int *, Tuple **, int *, bool *);
    static bool DD_Test_SIV(int, int, Tuple **const, Subscript *, Subscript *, int, int, Tuple *, int, int,
                            Tuple *, int, DVLIST *, int *, bool *);
    static bool DD_Test_Symbolic_SIV(int, Tuple **const, Subscript *, Subscript *, int, Tuple *, int, Tuple *,
                                    int, Tuple *, int, Tuple *, int, DVLIST *, Tuple **);
    static DVLIST *DD_MergeDirectionVectors(DVLIST *, DVLIST *, int, char *const);
    static bool DD_Test_MIV(int, char *const, int, Tuple **const, tagDDReference *, Subscript *,
                            tagDDReference *, Subscript *, DVLIST *, int *);
    static bool __fastcall DD_TestSeparableDependence(int n, char *const dirs, int depth,
        tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, int common,
        Tuple **const loops, DVLIST *dvs, DVLIST **out, unsigned *a, unsigned *b, Tuple **tup);
};

// Three callees in the file: the link then knows which arguments they do not read, and drops them from the calls.
// This is the whole body of the first (src/vect_dd/symbolic_siv.cpp),
__declspec(noinline) bool DataDependence::DD_Test_Symbolic_SIV(int, Tuple **const, Subscript *, Subscript *,
    volatile int a, Tuple *x, int offsetA, Tuple *extraA, volatile int b, Tuple *y, int, Tuple *extraB,
    int, DVLIST *, Tuple **)
{
    if (x && y && x->sym == y->sym && !offsetA && !extraA && !extraB)
        return true;
    (void)a;
    (void)b;
    return true;
}

// this is a short stand-in for the second (src/vect_dd/subq_100ed970.cpp has the real one), which reads the same arguments,
Tuple *DD_SeperableAdjacentLoopForBounds(Subscript *, Subscript *);
__declspec(noinline) bool DataDependence::DD_Test_SIV(int level, int common, Tuple **const loops,
    Subscript *first, Subscript *second, int factor1, int constant1, Tuple *, int factor2, int constant2,
    Tuple *, int, DVLIST *list, int *distance, bool *known)
{
    *known = false;
    Tuple *loop = level > common ? DD_SeperableAdjacentLoopForBounds(first, second) : loops[level];
    int d = (constant1 - constant2) / factor1;
    *distance = d;
    if (factor1 != factor2 || d > loop->field_28)
        return false;
    *known = true;
    list->directions[0] |= 3u << 2 * level;
    return true;
}

// and this one for the third (src/vect_dd/testmiv.cpp), which does not read its last argument.
extern bool DD_Try(int, char *, int, Tuple **, tagDDReference *, Subscript *, tagDDReference *, Subscript *, DVLIST *);
__declspec(noinline) bool DataDependence::DD_Test_MIV(int n, char *const levels, int depth, Tuple **const loops, tagDDReference *a,
    Subscript *x, tagDDReference *b, Subscript *y, DVLIST *result, int *)
{
    result->count = 0;
    DD_Try(n, levels, depth, loops, a, x, b, y, result);
    return result->count != 0;
}

// @ 0x100eccc0 forced 0,1,2,3,6,7,8,9,10,11,12,15,16,21,22,23,24,25,4,5,17,18,13,14,20,19; frame align pad; conv ?DD_Test_ZIV@DataDependence@@CI_NQAPAVTuple@@PAUSubscript@@1@Z dead=0; conv ?DD_SubscriptsFromCommonLoops@DataDependence@@CI_NHQADHQAPAVTuple@@@Z dead=3; order 0 25 < 18
bool __fastcall DataDependence::DD_TestSeparableDependence(int n, char *const dirs, int depth,
    tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, int common,
    Tuple **const loops, DVLIST *dvs, DVLIST **out, unsigned *a, unsigned *b, Tuple **tup)
{
    bool knownDistance = false;
    Tuple *constant1 = 0, *constant2 = 0;
    bool ziv = DD_IsZIV(s1, s2);
    *dvs->directions = (common & 7u) << 28;
    dvs->count = 1;
    // These early returns leave the accumulated vectors alone.
    if (!DD_SubscriptsFromCommonLoops(n, dirs, common, loops))
        return true;
    if (ziv) {
        if (!DD_Test_ZIV(loops, s1, s2))
            return false;
        if (depth == 1)
            *tup = 0;
        return true;
    }

    int scale1, scale2, offset1, offset2, stride, distance;
    Tuple *symbol1, *symbol2;
    bool possible = true;
    // Leaving the block early keeps one call of the MIV test for both ways into it.
    do {
        if (DD_IsSIV(s1, s2, &scale1, &symbol1, &offset1, &constant1,
                     &scale2, &symbol2, &offset2, &constant2, &stride, &ziv)) {
            int level = *dirs;
            *a = level;
            if (common < depth)
                return true;
            if (constant1 || constant2 || symbol1 || symbol2) {
                if (depth == 1)
                    possible = DD_Test_Symbolic_SIV(level, loops, s1, s2, scale1, symbol1, offset1, constant1,
                                                    scale2, symbol2, offset2, constant2, stride, dvs, tup);
                else
                    possible = true;
                break;
            }
            if (scale1 == scale2 || (scale1 <= 1 && scale2 <= 1)) {
                possible = DD_Test_SIV(level, common, loops, s1, s2, scale1, offset1, constant1,
                                       scale2, offset2, constant2, stride, dvs, &distance, &knownDistance);
                break;
            }
        }
        possible = DD_Test_MIV(n, dirs, common, loops, r1, s1, r2, s2, dvs, &distance);
    } while (0);
    if (possible)
        *out = DD_MergeDirectionVectors(*out, dvs, n, dirs);
    return possible;
}
