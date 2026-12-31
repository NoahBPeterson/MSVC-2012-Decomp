// Reference pairs in the vectoriser's data-dependence graph.
#include "block.h"
#include "vect.h"

struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    int field_10;
};
class DataDependence {
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
};

static VectInfo *info(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

static unsigned char &marked(Tuple *loop)
{
    return *(unsigned char *)&loop->field_24;
}

// The assumption keeps the load apart from the test (docs/codegen.md).
static __forceinline unsigned char isMarked(Tuple *loop)
{
    unsigned char mark = marked(loop);
    __assume(loop != 0);
    return mark;
}

// References in different inner loops must share an enclosing loop.
// @ 0x100ed270 forced 0,1,2,3,4,5,22,24,25,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21~,6,23
bool DataDependence::DD_DetermineCommonLoops(tagDDReference *a, tagDDReference *b,
                                              Tuple **const loops, int *common)
{
    Tuple *left = a->block->loop_tuple;
    Tuple *right = b->block->loop_tuple;
    int count;
    if (left == right) {
        count = 1;
        for (; left; left = info(left)->outer) {
            int level = info(left)->level;
            if (level >= 8)
                return false;
            loops[level] = left;
            ++count;
        }
    } else {
        for (Tuple *t = left; t; t = info(t)->outer)
            marked(t) = 0;
        for (Tuple *t = right; t; t = info(t)->outer)
            marked(t) = false;
        count = 1;
        for (; left; left = info(left)->outer)
            marked(left) = 1;
        for (; right; right = info(right)->outer)
            if (isMarked(right))
                break;
        if (isMarked(right)) {
            for (; right; right = info(right)->outer) {
                int level = info(right)->level;
                if (level >= 8)
                    return false;
                loops[level] = right;
                ++count;
            }
        } else {
            count = -1;
        }
    }
    *common = count - 1;
    return *common < 8;
}
