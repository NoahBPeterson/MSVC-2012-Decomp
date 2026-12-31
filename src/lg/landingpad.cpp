// build: ltcg
// lg.obj: whether a loop has, or can get, a landing pad.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagGRAPHNODE;
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;                             // +0
    char field_4[8];
    tagGRAPHNODE *sink;                                // +c
};
struct tagGRAPHNODE {
    char field_0[0xc];
    tagGRAPHEDGE *outgoing;                            // +c
};
struct tagBLOCK {
    tagBLOCK *next;                                    // +0
    tagBLOCK *prev;                                    // +4
    int field_8;
    tagGRAPHEDGE *outgoing;                            // +c
    char field_10[8];
    unsigned flags;                                    // +18
    Tuple *first;                                      // +1c
    Tuple *last;                                       // +20
    char field_24[0xac - 0x24];
    tagLOOP *loop;                                     // +ac
};
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                                   // +8
    tagBLOCK *landingPad;                              // +c
    tagBLOCK *field_10;                                // +10
    tagBLOCK *header;                                  // +14
    char field_18[0x4c - 0x18];
    unsigned flags;                                    // +4c
};

// The body is that of graph.obj (src/graph/links.cpp): the link has to see which registers it leaves alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}

// @ 0x101cd910 exact
int LgCanMakeLandingPad(tagLOOP *loop, tagFUNC *func)
{
    if (!loop)
        return 0;
    if (loop->flags & 1)
        return 0;
    tagBLOCK *header = loop->header;
    tagBLOCK *before = header->prev;
    if (before->first->next == before->last) {
        tagBLOCK *pad = before->prev;
        if (pad->loop == loop->parent) {
            loop->landingPad = pad;
            loop->field_10 = before;
            before->flags |= 0x8000000;
            return 1;
        }
    }
    // The block after this one that belongs to the loop: the header, or another one.
    tagBLOCK *entered;
    if (GrFindEdge((tagGRAPHNODE *)before, (tagGRAPHNODE *)header))
        entered = header;
    else {
        entered = 0;
        for (tagGRAPHEDGE *edge = before->outgoing; edge; edge = edge->nextOut)
            if (((tagBLOCK *)edge->sink)->loop == loop)
                entered = (tagBLOCK *)edge->sink;
    }
    if (entered)
        return 1;
    return 0;
}
