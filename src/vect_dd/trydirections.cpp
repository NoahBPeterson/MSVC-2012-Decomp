// Enumerate feasible directions for a group of dependent dimensions.
#include "vect.h"

struct tagDDReference;
struct DVLIST {
    int count;
    unsigned *directions;
};
class DataDependence {
    static bool DD_Trapezoidal_Banerjee(unsigned, tagDDReference *, Subscript *,
                                        tagDDReference *, Subscript *, int, Tuple **const);
    static void DD_Try(int, int, char *const, unsigned, DVLIST *, int, Tuple **const,
                       tagDDReference *, Subscript *, tagDDReference *, Subscript *);
};

static __forceinline unsigned setDirection(unsigned vector, int level, unsigned direction)
{
    int shift = level * 2;
    return (vector & ~(3u << shift)) | (direction << shift);
}

// @ 0x100eafd0 forced counts entry=1000 bi@5.0=0:0:0 fill; speed off
void DataDependence::DD_Try(int index, int n, char *const levels, unsigned vector,
                            DVLIST *result, int depth, Tuple **const loops,
                            tagDDReference *a, Subscript *x, tagDDReference *b, Subscript *y)
{
    // The third direction of a level is tried by the next round.
    for (; DD_Trapezoidal_Banerjee(vector, a, x, b, y, depth, loops); ++index) {
        if (index >= n) {
            result->directions[result->count++] = vector;
            return;
        }
        vector = setDirection(vector, levels[index], 1);
        DD_Try(index + 1, n, levels, vector, result, depth, loops, a, x, b, y);
        vector = setDirection(vector, levels[index], 3);
        DD_Try(index + 1, n, levels, vector, result, depth, loops, a, x, b, y);
        vector = setDirection(vector, levels[index], 2);
    }
}
