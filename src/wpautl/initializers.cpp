// One-word global initialisers from wpautl.obj. The address-named globals
// have no public names, so they carry their addresses; the wrapped globals
// have public names, and the functions carry their addresses.
#include "startup.h"

struct tagBV;
struct tagSSRTREE;

// @ 0x102952d0 exact
TupleType g_103f988c(TY_FLOAT, 8);

// @ 0x102952e0 exact
TupleType g_103f9880(TY_SIGNED, 4);

// @ 0x102952f0 exact
TupleType g_103f9884(TY_SIGNED, 8);

// @ 0x10295300 exact
TupleType g_103f9888(TY_UNSIGNED, 8);

// @ 0x10295310 exact
AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaDynInitializerSideEffect;

// @ 0x10295320 exact
AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;

// @ 0x10295330 exact
AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;

// @ 0x10295340 exact
AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;

// @ 0x10295350 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f987c;
