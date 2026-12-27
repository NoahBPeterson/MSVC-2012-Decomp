// Initialisers of the user-tunable inline heuristics InlOneCallSizeAdj4Usr to InlUserInlineSizeAdjUsr and of
// InlineLog, all 0 at the start, and of inline.obj's own copy of a tuple type.
// The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
#include "startup.h"

typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;

// @ 0x10257280 exact
AccessControlled<int, ValidateNoWorkerWrite> InlOneCallSizeAdj4Usr;

// @ 0x10257290 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPCriticalUsr;

// @ 0x102572a0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPFactor2Usr;

// @ 0x102572b0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPFactorUsr;

// @ 0x102572c0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPInline2GloboptAdjUsr;

// @ 0x102572d0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPInline2GloboptLoopAdjUsr;

// @ 0x102572e0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPMonsterDenomUsr;

// @ 0x102572f0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPNonLeafCalleeAdjUsr;

// @ 0x10257300 exact
AccessControlled<int, ValidateNoWorkerWrite> InlRPUnknownHighUsr;

// @ 0x10257310 exact
AccessControlled<int, ValidateNoWorkerWrite> InlSizeLimitUsr;

// @ 0x10257320 exact
AccessControlled<int, ValidateNoWorkerWrite> InlSpeedLimitUsr;

// @ 0x10257330 exact
AccessControlled<int, ValidateNoWorkerWrite> InlUserInlineSizeAdjUsr;

// @ 0x10257340 exact
AccessControlled<int, ValidateNoWorkerWrite> InlineLog;

// @ 0x10257350 exact
TupleType g_103e7a80(TY_SIGNED, 4);
