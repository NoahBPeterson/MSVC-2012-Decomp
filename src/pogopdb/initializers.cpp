// One-word global initialisers from pogopdb.obj: each clears the global
// it names. The functions carry their addresses; the AccessControlled
// globals have public names.
#include "startup.h"

struct ProfileSummary;

// @ 0x10296090 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103fa248;

// @ 0x102960a0 exact
AccessControlled<int *, ValidateNoWorkerWrite> g_103fa254;

// @ 0x102960b0 exact
AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;

// @ 0x102960c0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103fa250;

// @ 0x102960d0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

// @ 0x102960e0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;

// @ 0x102960f0 exact
AccessControlled<unsigned *, ValidateNoWorkerWrite> g_103fa24c;
