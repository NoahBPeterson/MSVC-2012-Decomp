#include "fleet/p2dpc_s016.h"
#include "context.h"

// ?InDPStubProcessing@@YIHXZ (0x100a3f60): __fastcall free function, unsigned return.
int __fastcall InDPStubProcessing();

struct DPCDebugState {
    char pad[0x394];
    int flags;
};

struct DPCDebugMid {
    char pad[8];
    DPCDebugState *field_8;
};

struct DPCDebugOuter {
    DPCDebugMid *field_0;
};

// @ 0x10234830 exact
int IsDPDebugInfoGenerationEnabled()
{
    if (InDPStubProcessing() && (((DPCDebugOuter *)tlsContext.func)->field_0->field_8->flags & 0x1000))
        return 1;
    return 0;
}
