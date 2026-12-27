// One-word global initialisers from pogoprepass.obj: each clears the global
// it names. The functions carry their addresses; the AccessControlled
// globals have public names.
// build: /O2 /Oi
#include "startup.h"
#include "pgdstreams.h"
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagCALLGRAPHNODE;

struct tagPOGODATASET;

// Without the barrier c2 puts the zeros into the data when it compiles the file (startup.h).
__forceinline PgdStreams::PgdStreams()
{
    _ReadWriteBarrier();
    memset(this, 0, sizeof *this);
}

// The __int64 counters are cleared one word at a time.
template <> __forceinline AccessControlled<__int64, ValidateNoWorkerWrite>::AccessControlled()
{
    ((volatile int *)&value)[0] = 0;
    ((volatile int *)&value)[1] = 0;
}

// @ 0x10296100 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoDataSetsRead;

// @ 0x10296110 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoHasEH;

// @ 0x10296120 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoSkipPGOPT;

// @ 0x10296130 exact
AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;

// @ 0x10296140 exact
PgdStreams g_103fa258;

// @ 0x10296150 exact
AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;

// @ 0x10296160 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;

// @ 0x10296170 exact
AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;

// @ 0x10296190 exact
AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;
