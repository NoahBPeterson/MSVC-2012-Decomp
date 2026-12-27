// One-word global initialisers from p2symtab.obj: each clears the wrapped global it names. The functions carry their
// addresses, and so do the three globals without public names.
#include "startup.h"

// @ 0x102849f0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea430;

// @ 0x10284a00 exact
AccessControlled<int, ValidateNoWorkerWrite> AlwaysOPfunctionTI;

// @ 0x10284a10 exact
AccessControlled<int, ValidateNoWorkerWrite> BitfieldoptSupported;

// @ 0x10284a20 exact
AccessControlled<int, ValidateNoWorkerWrite> ClrCallIL;

// @ 0x10284a30 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea44c;

// @ 0x10284a40 exact
AccessControlled<int, ValidateNoWorkerWrite> DebugCallSiteInfo;

// @ 0x10284a50 exact
AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;

// @ 0x10284a60 exact
AccessControlled<int, ValidateNoWorkerWrite> ExpectAssemblyLocations;

// @ 0x10284a70 exact
InterlockedCounter<long> ExtNumber;

// @ 0x10284a80 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea424;

// @ 0x10284ab0 exact
AccessControlled<int, ValidateNoWorkerWrite> GeneralizedHFA;

// @ 0x10284ac0 exact
AccessControlled<int, ValidateNoWorkerWrite> GeneralizedOPthunkx;
