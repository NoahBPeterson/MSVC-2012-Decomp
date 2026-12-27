// One-word global initialisers from ip-solver.obj: each clears the word it names. The functions
// have no public names and carry their addresses, as do seven of the globals.
#include "startup.h"

namespace InterProceduralSolver {
class CallGraphPass;
extern AccessControlled<CallGraphPass *, ValidateNoWorkerWrite> GlobalCallGraphPass;
}

// @ 0x10283d50 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f00;

// @ 0x10283d60 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f04;

// @ 0x10283d70 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f08;

// @ 0x10283d80 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7efc;

// @ 0x10283d90 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7ef8;

// @ 0x10283da0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f0c;

// @ 0x10283db0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7ef4;

// @ 0x10283dc0 exact
AccessControlled<InterProceduralSolver::CallGraphPass *, ValidateNoWorkerWrite> InterProceduralSolver::GlobalCallGraphPass;
