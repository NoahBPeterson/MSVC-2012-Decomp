#include "context.h"
struct tagBLOCK;
struct tagLOOP;
struct tagARC {
    tagARC *next, *nextPred;
    tagBLOCK *source;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagARC *preds;
    char field_c[12];
    unsigned flags;
    char field_1c[0x9c];
    int number;
};
struct Graph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    tagLOOP *loops;
};
enum LG_OPTIONS { MakeLandingPad = 4 };
int LgFindLoops(tagFUNC *, int);
void LgFindExitBlocks(tagLOOP *, tagFUNC *, int);
int LgMakeLandingPad(tagLOOP *, tagFUNC *);

// @ 0x10109910 forced 0,6,1,2,3,4,5,7,13,14,8,9,10,11,12
void LgBuildLoopGraphMinimal(tagFUNC *func, LG_OPTIONS options)
{
    unsigned char landingPad = ((unsigned char)options >> 2) & 1;
    tlsContext.maxLoopDepth = 0;
    tagBLOCK *block = func->graph->first;
    while (block) {
        for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
            if (arc->source->number >= block->number) {
                LgFindLoops(func, 0);
                for (tagBLOCK *p = func->graph->first; p; p = p->next)
                    p->flags &= ~0x18000000;
                LgFindExitBlocks(func->loops, func, 1);
                if (landingPad)
                    LgMakeLandingPad(func->loops, func);
                return;
            }
        }
        block = block->next;
    }
    func->loops = 0;
}
