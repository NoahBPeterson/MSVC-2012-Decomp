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
    static bool DD_IsSIV(Subscript *, Subscript *, int *, Tuple **, int *, Tuple **, int *, Tuple **,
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

// @ 0x100eccc0 open 88% frame: stride and distance have separate slots, and the link drops several unused arguments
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
    // Both MIV paths share a call site. Its last parameter is unused in this build.
    if (!DD_IsSIV(s1, s2, &scale1, &symbol1, &offset1, &constant1,
                  &scale2, &symbol2, &offset2, &constant2, &stride, &ziv)) {
        possible = DD_Test_MIV(n, dirs, common, loops, r1, s1, r2, s2, dvs, &distance);
    } else {
        int level = *dirs;
        *a = level;
        if (common < depth)
            return true;
        if (constant1 || constant2 || symbol1 || symbol2) {
            if (depth == 1)
                possible = DD_Test_Symbolic_SIV(level, loops, s1, s2, scale1, symbol1, offset1,
                                                constant1, scale2, symbol2, offset2, constant2, stride, dvs, tup);
        } else if (scale1 == scale2 || (scale1 <= 1 && scale2 <= 1)) {
            possible = DD_Test_SIV(level, common, loops, s1, s2, scale1, offset1, constant1,
                                   scale2, offset2, constant2, stride, dvs, &distance, &knownDistance);
        } else {
            possible = DD_Test_MIV(n, dirs, common, loops, r1, s1, r2, s2, dvs, &distance);
        }
    }
    if (possible)
        *out = DD_MergeDirectionVectors(*out, dvs, n, dirs);
    return possible;
}
