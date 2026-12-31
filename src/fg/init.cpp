// Flow graph construction.
#include "func.h"

char *getmem(unsigned pool, unsigned size);

// @ 0x101ae3e0 exact
tagFLOWGRAPH *__fastcall FgInitialize(int pool)
{
    tagFLOWGRAPH *g = (tagFLOWGRAPH *)getmem((unsigned)pool, 0x34);
    g->pool_int = pool;
    g->first_int = 0;
    g->last_int = 0;
    g->firstDFO = 0;
    g->dfoHead = 0;
    g->blockSize = 0xe0;
    g->arcSize_int = 0x38;
    g->freeBlocks = 0;
    g->freeArc = 0;
    return g;
}
