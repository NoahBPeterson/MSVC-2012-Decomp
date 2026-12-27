// One-word global initialisers from cg.obj: the heads and counters of the call graph. Each clears the global it names;
// the functions have no public names, so they carry their addresses.
#include "startup.h"

class CallGraph;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHNODELIST;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;
struct tagCGNSCC;

// @ 0x10255e70 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e5f54;

// @ 0x10255e80 exact
AccessControlled<tagCALLGRAPHNODELIST *, ValidateNoWorkerWrite> CGEntryPoints;

// @ 0x10255e90 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e5f50;

// @ 0x10255ea0 exact
AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;

// @ 0x10255eb0 exact
AccessControlled<tagCALLGRAPHCALLSITE *, ValidateNoWorkerWrite> g_103e5f4c;

// @ 0x10255ec0 exact
AccessControlled<tagCALLGRAPHEDGE *, ValidateNoWorkerWrite> g_103e5f48;

// @ 0x10255ed0 exact
AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// @ 0x10255ee0 exact
AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;

// @ 0x10255ef0 exact
AccessControlled<int, ValidateNoWorkerWrite> ECGBuilt;

// @ 0x10255f00 exact
AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;
