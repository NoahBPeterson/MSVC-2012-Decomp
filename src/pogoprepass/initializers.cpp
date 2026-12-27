// One-word global initialisers from pogoprepass.obj: each clears the global
// it names. The functions carry their addresses; the AccessControlled
// globals have public names.
// build: /O2 /Oi
#include "startup.h"

struct tagCALLGRAPHNODE;

extern char *g_103fa258;
extern "C" void *__cdecl memset(void *, int, unsigned int);
struct tagPOGODATASET;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;

// @ 0x10296100 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoDataSetsRead;

// @ 0x10296110 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoHasEH;

// @ 0x10296120 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoSkipPGOPT;

// @ 0x10296130 exact
AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;

// @ 0x10296140 exact
void sub_10296140()
{
    // The 8-byte global is cleared with memset.
    memset(&g_103fa258, 0, 8);
}

// @ 0x10296150 exact
AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;

// @ 0x10296160 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;

// @ 0x10296170 exact
void sub_10296170()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&PogoPrepTotalDynInst.value)[0] = 0;
    ((volatile int *)&PogoPrepTotalDynInst.value)[1] = 0;
}

// @ 0x10296190 exact
void sub_10296190()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&PogoPrepTotalStaInst.value)[0] = 0;
    ((volatile int *)&PogoPrepTotalStaInst.value)[1] = 0;
}
