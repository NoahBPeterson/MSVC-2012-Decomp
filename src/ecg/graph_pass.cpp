#include "invasion.h"
#include "context.h"

struct tagCALLGRAPHNODELIST {
    tagCALLGRAPHNODELIST *next;
    tagCALLGRAPHNODE *node;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
extern AccessControlled<tagCALLGRAPHNODELIST *, ValidateNoWorkerWrite> CGEntryPoints;
extern AccessControlled<int, ValidateNoWorkerWrite> ECGBuilt;
char *getmem(unsigned, unsigned);
void freemem(tagMEMPOOL);
void ECGCompleteEntryPointList();
void CgBuildEntryPointList();
void ECGBuildExtendedCallGraph(tagSYMLIST *);
void ECGInvasionEscapeAnalysisIterate();
void ECGDecideDevirtualization(tagCALLGRAPHNODE *);
void ECGFinalizeExtendedCallGraph();
struct tagCALLGRAPHEDGE;
tagCALLGRAPHEDGE *CgAddCallEdge(tagCALLGRAPHNODE *, tagSYMBOL *, unsigned);

// @ 0x10136030 forced reg _node$1 edi; reg _symbols$1 ebx; frame align pad
void ECGBuildExtendedCallGraph()
{
    freemem(GraphPool);
    // The list head lives in ebx in the original (the node cursor takes edi).
    tagSYMLIST *symbols = 0;
    if (!CGnodes.value)
        return;
    ECGCompleteEntryPointList();
    CgBuildEntryPointList();
    if (!CGEntryPoints.value)
        return;
    for (tagCALLGRAPHNODELIST *p = CGEntryPoints.value; p; p = p->next) {
        tagCALLGRAPHNODE *node = p->node;
        if (node->symbol->flags & 0x8000) {
            tagSYMLIST *item = (tagSYMLIST *)getmem(GraphPool, sizeof(tagSYMLIST));
            item->symbol = node->symbol;
            item->next = symbols;
            symbols = item;
        }
    }
    ECGBuildExtendedCallGraph(symbols);
    ECGBuilt.value = 1;
    freemem(GraphPool);
}

// @ 0x1013ab90 forced 0,1,7,2,4,6,8,3,5; frame align pad
void ECGAddCallGraphEdges(tagCALLGRAPHNODE *node)
{
    if (!(node->flags & 2))
        return;
    for (unsigned short i = node->firstSite; i != node->endSite; ++i) {
        CallSite *site = &node->sites[i - node->firstSite];
        if (site->callee)
            CgAddCallEdge(node, site->callee, i);
        if (site->alternate)
            CgAddCallEdge(node, site->alternate, i);
    }
}

// @ 0x1013a8f0 forced frame align pad
void ECGFinalizeAfterWpaTopDown()
{
    if (!TypeSystem::DoTypeOptimizations())
        return;
    ECGInvasionEscapeAnalysisIterate();
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        tlsContext.funcSymbol = node->symbol;
        ECGDecideDevirtualization(node);
    }
    ECGFinalizeExtendedCallGraph();
    if (TypeSystem::builder.value)
        TypeSystem::builder.value->DestroyTypes();
    freemem(Pool39);
    freemem(Pool42);
}
