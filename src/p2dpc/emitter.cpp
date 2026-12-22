// DPCCodeEmitter: methods that write declarations and expressions into the HLSL text buffer.
// The bodies are placeholders. Each one needs the exact helper calls, string constants and
// register allocation of cl 17.00.61030 before it can match; see the note on each marker.
#include "fleet/p2dpc_main.h"

// @ 0x10229e90 open other: constructor copies fields from tagFUNC; helper layout not reconstructed
DPCCodeEmitter::DPCCodeEmitter(tagFUNC *) {}

// @ 0x1022f1b0 open other: needs the array-declaration helper calls and thread-local state
void DPCCodeEmitter::GenDeclForSymUsingArray(tagSYM *, int) {}

// @ 0x1022f540 open other: iterates every symbol and calls the declaration helpers
void DPCCodeEmitter::GenDecls() {}

// @ 0x10233860 open other: needs the double-use helper and the exact format string
void DPCCodeEmitter::GenWriteDouble(Tuple *, Tuple *, const char *, unsigned int) {}

// @ 0x10232850 open other: walks the symbol table and needs exact callback signatures
void DPCCodeEmitter::GenSideEffects() {}

// @ 0x10232c70 open other: needs the text-buffer appends and operator helpers in order
void DPCCodeEmitter::GenTagOp(Tuple *) {}

// @ 0x10231e10 open other: comparison lowering needs IsTuplePtr and GenVarDecl
void DPCCodeEmitter::GenOpCmp(Tuple *, int, int, int) {}

// @ 0x1022ea50 open other: long macro-emitting sequence with string globals
void DPCCodeEmitter::GenBufferMemOpMacros() {}

// @ 0x1022c3b0 open other: needs CFInfo layout and the dominance/tree helper calls
void DPCCodeEmitter::CollectControlFlowInformation() {}

// @ 0x10234c90 open other: large intrinsic switch with exact opcode constants
void DPCCodeEmitter::LowerIntrinsics(int, Tuple *) {}

template<int N>
void DPCCodeEmitter::GenMemoryOp(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int) {}

// The six instantiations of GenMemoryOp. cl 17.00 numbers the non-type template argument in
// the symbol with a one-character code; instantiating this extra <5> keeps the codes for the
// six real ones at $00, $01, $02, $03, $04 and $0A.
// @ 0x10226be0 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<0>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
// @ 0x10226e90 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<1>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
// @ 0x10227120 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<2>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
// @ 0x102273f0 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<3>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
// @ 0x10227710 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<4>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
template void DPCCodeEmitter::GenMemoryOp<5>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
// @ 0x102279f0 open other: needs the memory-op helper calls and exact operand order
template void DPCCodeEmitter::GenMemoryOp<10>(Tuple *, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
