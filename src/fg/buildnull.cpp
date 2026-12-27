// Building the initial, empty flow graph of a function.
#include "fleet/flowblocks_t192.h"
#include "context.h"

struct tagFLOWGRAPH;
tagFLOWGRAPH *__fastcall FgInitialize(int);
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);

// @ 0x101ae390 forced frame align pad
void __fastcall FgBuildNullFlowGraph(tagFUNC *func, Tuple *a, Tuple *b, int n)
{
    tlsContext.blockCount = 0;
    tlsContext.arcCount = 0;
    func->graph = FgInitialize(n);
    FgInsertBlock(func, 0, a, b);
}
