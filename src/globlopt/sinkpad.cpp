// Resetting the sink-pad flags before the block is optimised.
#include "loop.h"
#include "context.h"

struct tagBLOCK;
struct tagFUNC;

void __fastcall GoptOptimizeBlock(tagBLOCK *b, tagFUNC *f);

// @ 0x10158e20 forced frame align pad
void __fastcall LoptOptimizeSinkPad(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *block = loop->sinkPad;
    tlsContext.sharesCse = 0;
    tlsContext.tls_de60 = 0;
    GoptOptimizeBlock(block, func);
}
