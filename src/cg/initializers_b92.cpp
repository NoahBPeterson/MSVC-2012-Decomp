// One-word global initialisers from cg.obj: the heads and counters of the call graph. Each clears the global it names;
// the functions have no public names, so they carry their addresses.
class ValidateNoWorkerWrite {};
// The volatile makes every store a plain `mov` of a constant, as in the original (cl /O1 writes `and [x], 0` otherwise).
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
class CallGraph;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHNODELIST;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;
struct tagCGNSCC;

extern volatile int g_103e5f54; // CgIdentifyRecursion clears it before it walks the components
extern AccessControlled<tagCALLGRAPHNODELIST *, ValidateNoWorkerWrite> CGEntryPoints;
extern volatile int g_103e5f50; // next index of a node in the search for components
extern AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;
extern tagCALLGRAPHCALLSITE *volatile g_103e5f4c; // free list of call sites
extern tagCALLGRAPHEDGE *volatile g_103e5f48;     // free list of call edges
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<int, ValidateNoWorkerWrite> ECGBuilt;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;

// @ 0x10255e70 exact
void sub_10255e70()
{
    g_103e5f54 = 0;
}

// @ 0x10255e80 exact
void sub_10255e80()
{
    CGEntryPoints.value = 0;
}

// @ 0x10255e90 exact
void sub_10255e90()
{
    g_103e5f50 = 0;
}

// @ 0x10255ea0 exact
void sub_10255ea0()
{
    CGNodeSccs.value = 0;
}

// @ 0x10255eb0 exact
void sub_10255eb0()
{
    g_103e5f4c = 0;
}

// @ 0x10255ec0 exact
void sub_10255ec0()
{
    g_103e5f48 = 0;
}

// @ 0x10255ed0 exact
void sub_10255ed0()
{
    CGnodes.value = 0;
}

// @ 0x10255ee0 exact
void sub_10255ee0()
{
    CallGraphInstance.value = 0;
}

// @ 0x10255ef0 exact
void sub_10255ef0()
{
    ECGBuilt.value = 0;
}

// @ 0x10255f00 exact
void sub_10255f00()
{
    EntryOrderList.value = 0;
}
