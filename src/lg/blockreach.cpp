#include "func.h"
struct tagBLOCK;
struct tagGRAPH;
void GrInitUnvisited(tagGRAPH *graph);
int LgB1ReachesB2Search(tagBLOCK *at, tagBLOCK *target, tagBLOCK *avoid);

// 1 when control can get from b1 to b2.
// @ 0x10086110 exact
int LgB1ReachesB2(tagFUNC *func, tagBLOCK *b1, tagBLOCK *b2)
{
    GrInitUnvisited((tagGRAPH *)func->graph);
    return LgB1ReachesB2Search(b1, b2, b2);
}
