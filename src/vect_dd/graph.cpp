// build: /Ob1
#include "vect.h"
#include "context.h"

struct tagBLOCK {
    tagBLOCK *next, *prev;
    char field_8[0x18];
    Tuple *last;
    char field_24[8];
    int field_2c, discovery;
    char field_34[0x14];
    int field_48, field_4c;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    int field_c;
    Tuple *loops;
};
struct tagDDEdge {
    tagDDEdge *next;
    char field_4[0x1c];
    int count;
    char field_24[0x10];
};
char *getmem(unsigned, unsigned);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void SsaSetContainingBlocks(tagFUNC *);
void VNF_WalkLoopsHelper(tagFUNC *, Tuple *, Tuple *(*)(tagFUNC *, Tuple *));

class DataDependence {
    static void DD_InitializeLoopSCCDiscovery(Tuple *);
    static void DD_DiscoverLoopSCCs(int, Tuple *, int *, int *, tagBLOCK *[], int *);
    static void DD_ClimbStmtDDGraph(tagBLOCK *, int, int *, int *, tagBLOCK **, int *);
    static void DD_SetDoLoopLevels(Tuple *, int);
    static Tuple *DD_TrapezoidalAnalysis(tagFUNC *, Tuple *);
    static Tuple *DD_ConvertPointersToArrays(tagFUNC *, Tuple *);
    static void DD_ParseStmt(tagBLOCK *);
    static bool DD_BuildLoopCarriedGraph(tagFUNC *);
    static void DD_TestReferences(tagFUNC *, Tuple *, bool *);
public:
    static void DD_BuildSCC(tagFUNC *);
    static bool DD_BuildGraph(tagFUNC *);
};

static __forceinline VectInfo *LoopInfo(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

static __forceinline tagBLOCK *MarkerBlock(Tuple *marker)
{
    return (tagBLOCK *)marker->field_28;
}

// A loop terminator redirects the walk through the following block marker.
static __forceinline tagBLOCK *NextStatement(tagBLOCK *block)
{
    Tuple *stmt = block->last->prev;
    return stmt->kind == 0x1f ? MarkerBlock(stmt->next) : block->next;
}

// @ 0x10191120 forced 0,1,2,4,6,7,8,9,3,5
void DataDependence::DD_InitializeLoopSCCDiscovery(Tuple *loop)
{
    VectInfo *info = LoopInfo(loop);
    tagBLOCK *end = MarkerBlock(info->endMarker);
    for (tagBLOCK *b = MarkerBlock(info->firstMarker); b != end; b = NextStatement(b)) {
        Tuple *stmt = b->last->prev;
        if (stmt->opcode == 0x556)
            DD_InitializeLoopSCCDiscovery(stmt);
        b->discovery = 0;
        b->field_48 = 0;
        b->field_4c = 0;
        b->field_2c = 0;
    }
}

// @ 0x10191180 forced 0,1,9,2,4,5,6,8,10,3,7; frame align pad
void DataDependence::DD_DiscoverLoopSCCs(int level, Tuple *loop, int *index, int *top,
                                         tagBLOCK *stack[], int *component)
{
    VectInfo *info = LoopInfo(loop);
    tagBLOCK *end = MarkerBlock(info->endMarker);
    for (tagBLOCK *b = MarkerBlock(info->firstMarker); b != end; b = NextStatement(b)) {
        Tuple *stmt = b->last->prev;
        if (stmt->opcode == 0x556)
            DD_DiscoverLoopSCCs(level, stmt, index, top, stack, component);
        if (!b->discovery)
            DD_ClimbStmtDDGraph(b, level, index, top, stack, component);
    }
}

// @ 0x101910b0 forced frame align pad
void DataDependence::DD_BuildSCC(tagFUNC *func)
{
    int top = 0, index = 0, component = 0;
    tagBLOCK **stack = (tagBLOCK **)getmem(0x21, 1024 * sizeof(tagBLOCK *));
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    SsaSetContainingBlocks(func);
    for (Tuple *loop = func->loops; loop; loop = LoopInfo(loop)->sibling) {
        DD_InitializeLoopSCCDiscovery(loop);
        DD_DiscoverLoopSCCs(1, loop, &index, &top, stack, &component);
    }
}

// @ 0x100ec990 forced 0,1,2,3,5,6,4; frame align pad; conv ?DD_TestReferences@DataDependence@@CIXPAUtagFUNC@@PAVTuple@@PA_N@Z dead=0
bool DataDependence::DD_BuildLoopCarriedGraph(tagFUNC *func)
{
    tlsContext.tls_f5b8 = (tagDDEdge *)getmem(0x21, 4096 * sizeof(tagDDEdge));
    tlsContext.tls_f5b8->count = 1;
    Tuple *next;
    for (Tuple *loop = func->loops; loop; loop = next) {
        next = LoopInfo(loop)->sibling;
        bool failed;
        DD_TestReferences(func, loop, &failed);
        if (failed)
            return false;
    }
    return true;
}

// @ 0x1015f5b0 forced 0,1,2,3,4,6,5; hold 0 12 < 10; hold 0 11 < 9
bool DataDependence::DD_BuildGraph(tagFUNC *func)
{
    tlsContext.tls_f5d5 = true;
    tlsContext.tls_f5c0 = 0;
    DD_SetDoLoopLevels(func->loops, 1);
    VNF_WalkLoopsHelper(func, func->loops, DD_TrapezoidalAnalysis);
    for (tagBLOCK *b = func->graph->last; b; b = b->prev)
        DD_ParseStmt(b);
    VNF_WalkLoopsHelper(func, func->loops, DD_ConvertPointersToArrays);
    if (DD_BuildLoopCarriedGraph(func))
        return true;
    tlsContext.tls_f5d5 = false;
    return false;
}
