#include "block.h"
enum tagMEMPOOL { POOL_7 = 7 };
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
void freemem(tagMEMPOOL pool);

// Forgets the reach information of every block and frees its pool.
// @ 0x10083240 exact
void LgFreeReachInfoGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *b = graph->first; b; b = b->next)
        b->reachInfo = 0;
    freemem(POOL_7);
}
