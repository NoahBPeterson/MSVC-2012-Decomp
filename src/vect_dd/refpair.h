// Reference pairs in the vectoriser's data-dependence graph (refpair.cpp, refpairedge.cpp).
#pragma once
#include "block.h"
#include "vect.h"

struct tagDDEdge {
    tagDDEdge *next;
    tagDDEdge *prevIn, *nextIn;
    tagDDEdge *prevOut, *nextOut;
    Tuple *source, *target, *loop;
    int level, count;
    unsigned vector;
    int field_2c, kind;
};
struct EdgeLists {
    tagDDEdge *incoming, *outgoing;
};
struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    EdgeLists *edges;
};
enum DD_Direction { Forward = 1, Backward = 2, Equal = 3 };
struct DVLIST {
    int count;
    unsigned *directions;
};
class DataDependence {
    static tagDDEdge *DD_AllocateEdge();
    static unsigned DD_ReverseDirectionVector(unsigned);
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
    static void DD_CreateReferencePairEdges2(tagDDReference *, tagDDReference *, int, Tuple **const, DVLIST *, Tuple *, int);
    static void DD_CreateReferencePairEdge(DD_Direction, unsigned, int, int, tagDDReference *, tagDDReference *, Tuple *);
};
