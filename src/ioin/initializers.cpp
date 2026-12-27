// One-word global initialisers from ioin.obj. The wrapped globals have
// public names, and the functions carry their addresses.
#include "startup.h"

// @ 0x102953c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;

// @ 0x102953d0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;

// @ 0x102953e0 exact
AccessControlled<int (__fastcall *)(void), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;
