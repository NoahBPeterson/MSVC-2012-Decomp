// Resetting the sink-pad flags before the block is optimised.
#include "context.h"

struct tagBLOCK;
struct tagFUNC;
struct tagLOOP {
    char pad_0[0x1c];
    tagBLOCK *block;                               // 0x1c
};

void __fastcall GoptOptimizeBlock(tagBLOCK *b, tagFUNC *f);

// @ 0x10158e20 forced frame align pad
void __fastcall LoptOptimizeSinkPad(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *block = loop->block;
    tlsContext.sharesCse = 0;
    tlsContext.tls_de60 = 0;
    GoptOptimizeBlock(block, func);
}
