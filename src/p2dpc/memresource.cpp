// Memory resource store helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"


// (also written as 0x102314f0 in src/p2dpc/emit.cpp, exact there; that one counts)
void DPCCodeEmitter::GenMemResourceStoreComplete()
{
    text.Append(")");
    text.Append(";");
}
