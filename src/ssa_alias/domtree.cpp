// The dominator tree, and a new entry in the table of definitions for a forward edge.
#include "context.h"
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    int field_8[0x1a];                                  // 0x08
    tagBLOCK *field_70;                                 // 0x70, zero for the blocks collected below
};

struct tagGRAPH {
    tagBLOCK *first;                                    // 0x00
    tagBLOCK *last;                                     // 0x04
};

struct tagFUNC {
    int field_0[2];                                     // 0x00
    tagGRAPH *graph;                                    // 0x08
};

struct tagBV {
    int field_0;                                        // 0x00
    int pool : 8;                                       // 0x04
    unsigned size : 24;
};

enum tagMEMPOOL { MEMPOOL_17 = 0x17 };

struct SsaUse;
struct SsaDefUses {
    unsigned count;                                     // 0x0
    unsigned capacity;                                  // 0x4
    SsaUse *list;                                       // 0x8, two words each
};

char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void GrInitUnvisited(tagGRAPH *graph);
void GrInitUnvisited2(tagGRAPH *graph);
void SsaDeriveDomTree(tagBLOCK *block);

// @ 0x10084c10 forced 0,4,1,3,2,5; frame align pad; order 0 13 < 14; order 0 7 < 8; order 0 19 < 20
void SsaComputeDomTree(tagFUNC *func)
{
    tlsContext.pathLength = 0;
    tlsContext.tls_114d0 = (tagBLOCK **)getmem(MEMPOOL_17, tlsContext.blockCount * sizeof(tagBLOCK *));
    ((char *&)tlsContext.byNumber) = getmem(MEMPOOL_17, tlsContext.blockCount * 4);
    ((char *&)tlsContext.children) = getmem(MEMPOOL_17, tlsContext.blockCount * 4);
    tagBV *bv = BvAllocPbv(MEMPOOL_17);
    bv->pool = MEMPOOL_17;
    tlsContext.tls_114f4 = bv;
    GrInitUnvisited(func->graph);
    GrInitUnvisited2(func->graph);
    SsaDeriveDomTree(func->graph->first);
    for (tagBLOCK *block = func->graph->last; block; block = block->prev) {
        if (!block->field_70) {
            tlsContext.tls_114d0[((unsigned &)tlsContext.pathLength)] = block;
            ++((unsigned &)tlsContext.pathLength);
        }
    }
}
