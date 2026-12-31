// build: /Ob1
// Gives a loop bound's coefficient for an index, for the loop at a level around a reference.
#include "block.h"
#include "vect.h"


struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    char field_10[0xc];
};

class DataDependence {
    static int DD_ExtractLoopBound(Tuple *, bool, int, int);
    static int DD_ExtractLoopBoundCoeff_ForRef(int, int, bool, int, Tuple *[], tagDDReference *);
};

static __forceinline VectInfo *LoopInfo(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

// @ 0x100eae70 forced 0,1,7/2,3,4,5,6; conv ?DD_ExtractLoopBound@DataDependence@@CIHPAVTuple@@_NHH@Z dead=2
int DataDependence::DD_ExtractLoopBoundCoeff_ForRef(int level, int index, bool upper, int common,
                                                   Tuple *loops[], tagDDReference *ref)
{
    Tuple *loop;
    if (level <= common)
        loop = loops[level];
    else {
        Tuple *p = ref->block->loop_tuple;
        loop = p;
        if (LoopInfo(p)->level != level) {
            do {
                if (LoopInfo(p)->level == level) {
                    loop = p;
                    break;
                }
                p = LoopInfo(p)->outer;
            } while (p);
        }
    }
    return DD_ExtractLoopBound(loop, upper, level, index);
}
