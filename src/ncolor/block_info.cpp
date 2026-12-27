// Prepare block numbering, dominance information and per-block allocator state.
#include "context.h"
struct tagSYMBOL;
struct tagHOTZONE;
struct tagNCOLTUPNUMLIST;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0xb4];
    unsigned number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char pad_4[4];
    tagFLOWGRAPH *graph;
};
struct BlockData {
    char fields[0x34];
};
struct ClusterSlot {
    char fields[0x18];
};
struct tagNCOLMINLIVE {
    char fields[0x10];
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
char *getmem(unsigned, unsigned);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgBuildFlowGraph(tagFUNC *, int);
void FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void FgRemoveDuplicateArcs(tagFUNC *);
void NColBuildHotZones(tagFUNC *);
int NColForceSinkAndLandingPads(tagHOTZONE *, tagFUNC *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators(tagFUNC *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
int PogoFgAnnotateFlowGraph(tagFUNC *);

// @ 0x10081e50 forced 0,14,15,16,17,18,1,2,6,11,13,12/3,4,5,7,8,9,10; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; frame align pad
void NColBlockInfo(tagFUNC *func)
{
    if (!((volatile int &)tlsContext.optimizing) || FWvmSafe.value) {
        FgBuildFlowGraphMinimal(func, false);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
    } else {
        if (tlsContext.profileMode == 2 && ((volatile int &)tlsContext.optimizing) && tlsContext.favorSpeed)
            tlsContext.rebuilding = 1;
        FgBuildFlowGraph(func, 0);
        FgDFOReorderLoopRecogEx(func, 0, 1);
        if (tlsContext.profileMode == 2 && ((volatile int &)tlsContext.optimizing) && !FWvmSafe.value && tlsContext.favorSpeed) {
            tlsContext.rebuilding = 0;
            PogoFgAnnotateFlowGraph(func);
        }
        FgRemoveDuplicateArcs(func);
        NColBuildHotZones(func);
        if (NColForceSinkAndLandingPads(tlsContext.zones, func)) {
            FgFreeDomInfoGraph(func->graph);
            FgNumberBlocksHelper(func->graph, func->symbol, 1);
            FgFindDominatorsGraph(func->graph);
        }
        LgFindReachableGraph(func->graph);
        FgFindPostDominators(func);
    }

    unsigned count = func->graph->last->number + 1;
    tlsContext.tls_f690 = count;
    tlsContext.blockData = (BlockData *)getmem(8, count * sizeof(BlockData));
    tlsContext.blocks = (tagBLOCK **)getmem(8, count * sizeof(tagBLOCK *));
    unsigned i = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        tlsContext.blocks[i++] = b;
    tlsContext.tls_f68c = (tagNCOLMINLIVE *)getmem(8, count * sizeof(tagNCOLMINLIVE));
    tlsContext.pressure = (unsigned *)getmem(8, count * sizeof(unsigned));
    tlsContext.tls_f680 = (ClusterSlot *)getmem(8, count * sizeof(ClusterSlot));
    tlsContext.appearances = (tagNCOLTUPNUMLIST **)getmem(8, count * sizeof(tagNCOLTUPNUMLIST *));
}
