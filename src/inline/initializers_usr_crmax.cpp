// Initialisers of the user-tunable inline heuristics InlCRMaxUsr to InlLifeTimesUnknownMaxUsr, all 0 at the start
// (InlInitUsrSetting in settings.cpp copies them). The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
#include "startup.h"

typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;

// @ 0x102570c0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlCRMaxUsr;

// @ 0x102570d0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlCodeAddrArgSpeedWeightUsr;

// @ 0x102570e0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlConstArgSpeedWeightUsr;

// @ 0x102570f0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlDataAddrArgSpeedWeightUsr;

// @ 0x10257100 exact
AccessControlled<int, ValidateNoWorkerWrite> InlDenomUsr;

// @ 0x10257110 exact
AccessControlled<int, ValidateNoWorkerWrite> InlFewCallSizeAdjUsr;

// @ 0x10257120 exact
AccessControlled<int, ValidateNoWorkerWrite> InlFoldCmpSpeedWeightUsr;

// @ 0x10257130 exact
AccessControlled<int, ValidateNoWorkerWrite> InlFoldInLoopCmpSpeedWeightUsr;

// @ 0x10257140 exact
AccessControlled<int, ValidateNoWorkerWrite> InlInlinedPureFunctionWeightUsr;

// @ 0x10257150 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLifeTimesCriticalUsr;

// @ 0x10257160 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLifeTimesFactor2Usr;

// @ 0x10257170 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLifeTimesFactorUsr;

// @ 0x10257180 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLifeTimesMonsterDenomUsr;

// @ 0x10257190 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLifeTimesUnknownMaxUsr;
