#include "block.h"
#include "vect.h"
struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    int field_10, depth, dimensions;
};
enum DD_Direction { Forward = 1 };
struct DVLIST {
    int count;
    unsigned *directions;
};
char *getmem(unsigned, unsigned);
class DataDependence {
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
    static void DD_CreateReferencePairEdges2(tagDDReference *, tagDDReference *, int, Tuple **const, DVLIST *, Tuple *, int);
    static void DD_CreateReferencePairEdge(DD_Direction, unsigned, int, int, tagDDReference *, tagDDReference *, Tuple *);
    static void DD_MarkNestWithBadDD(Tuple *);
    static void DD_AddAllEdges(tagDDReference *, tagDDReference *);
    static void DD_CreateSelfReferenceOutput(tagDDReference *);
};

// @ 0x100eddf0 forced 0,1,3/2; shrinkwrap off; conv ?DD_CreateReferencePairEdges2@DataDependence@@CIXPAUtagDDReference@@0HQAPAVTuple@@PAUDVLIST@@PAV3@H@Z dead=2,3,6; speed off
void DataDependence::DD_AddAllEdges(tagDDReference *a, tagDDReference *b)
{
    Tuple *loops[8];
    int common;
    if (DD_DetermineCommonLoops(a, b, loops, &common)) {
        DVLIST *list = (DVLIST *)getmem(0x21, sizeof(DVLIST));
        unsigned *directions = (unsigned *)getmem(0x21, sizeof(unsigned));
        unsigned vector = (common & 7u) << 28;
        list->directions = directions;
        directions[0] = vector;
        list->count = 1;
        DD_CreateReferencePairEdges2(a, b, common, loops, list, 0, 0);
    } else {
        DD_MarkNestWithBadDD(a->block->loop_tuple);
        DD_MarkNestWithBadDD(b->block->loop_tuple);
    }
}

// @ 0x100ed5d0 forced 0,6,11,7,8,9,10,1/2,3,4,5; reg ref edi; reg depth esi; speed off
void DataDependence::DD_CreateSelfReferenceOutput(tagDDReference *ref)
{
    int depth = ref->depth;
    int dimensions = ref->dimensions;
    if (!dimensions) {
        for (Subscript *s = (Subscript *)ref->statement->field_14; s; s = s->next) {
            if (!s->field_c)
                ++dimensions;
            ref->dimensions = dimensions;
        }
    }
    if (depth <= dimensions)
        return;
    int difference = depth - dimensions;
    for (int level = 1; level <= difference; ++level) {
        unsigned shift = 2 * level;
        unsigned vector = (depth & 7u) << 28;
        vector = (vector & ~(3u << shift)) | (1u << shift);
        DD_CreateReferencePairEdge(Forward, vector, level, shift, ref, ref, 0);
    }
}
