// One-word global initialiser from workqueue.obj. The global has a public
// name; the function carries its address.
#include "startup.h"

class WorkQueue;

// @ 0x10295220 exact
AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
