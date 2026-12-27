// HLSL emitter helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

// @ 0x102323e0 forced frame align pad
void DPCCodeEmitter::GenReadDouble(Tuple *a, Tuple *b)
{
    GenDoubleUse(a, 1);
    text.Append("=");
    GenMemResourceLoad(b, 0, 0);
    text.Append(";");
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
    GenDoubleUse(a, 0);
    text.Append("=");
    GenMemResourceLoad(b, 1, 0);
    text.Append(";");
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}
