// DPCCodeEmitter: methods that write declarations and expressions into the HLSL text buffer.
// The bodies are placeholders. Each one needs the exact helper calls, string constants and
// register allocation of cl 17.00.61030 before it can match; see the note on each marker.
#include "fleet/p2dpc_main.h"

// @ 0x10229e90 open other: constructor copies fields from tagFUNC; helper layout not reconstructed
DPCCodeEmitter::DPCCodeEmitter(tagFUNC *) {}

// @ 0x10231e10 open other: comparison lowering needs IsTuplePtr and GenVarDecl
void DPCCodeEmitter::GenOpCmp(Tuple *, int, int, int) {}

// @ 0x1022c3b0 open other: needs CFInfo layout and the dominance/tree helper calls
void DPCCodeEmitter::CollectControlFlowInformation() {}

// @ 0x10234c90 open other: large intrinsic switch with exact opcode constants
void DPCCodeEmitter::LowerIntrinsics(int, Tuple *) {}
