// Data-parallel (DP) stub processing: whether the current context carries the
// stub flag.
#include "context.h"

// The DP context: bit 0x8000000 at 0x5c marks stub processing.
struct DpContext {
    char field_0[0x5c];
    unsigned long field_5c;             // 0x5c
};

// @ 0x100a3f60 forced 0,1,3,4,2; speed on
int InDPStubProcessing(void)
{
    DpContext *ctx = (DpContext *)((int &)tlsContext.funcSymbol);
    if (ctx && (ctx->field_5c & 0x8000000))
        return 1;
    return 0;
}
