// One-word global initialisers from ip-solver.obj: each clears the word it names. The functions
// have no public names and carry their addresses, as do seven of the globals.
class ValidateNoWorkerWrite {};

// volatile: the original stores with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7ef4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7ef8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7efc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f00;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f04;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f08;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f0c;
namespace InterProceduralSolver {
class CallGraphPass;
extern AccessControlled<CallGraphPass *, ValidateNoWorkerWrite> GlobalCallGraphPass;
}

// @ 0x10283d50 exact
void sub_10283d50()
{
    g_103e7f00.value = 0;
}

// @ 0x10283d60 exact
void sub_10283d60()
{
    g_103e7f04.value = 0;
}

// @ 0x10283d70 exact
void sub_10283d70()
{
    g_103e7f08.value = 0;
}

// @ 0x10283d80 exact
void sub_10283d80()
{
    g_103e7efc.value = 0;
}

// @ 0x10283d90 exact
void sub_10283d90()
{
    g_103e7ef8.value = 0;
}

// @ 0x10283da0 exact
void sub_10283da0()
{
    g_103e7f0c.value = 0;
}

// @ 0x10283db0 exact
void sub_10283db0()
{
    g_103e7ef4.value = 0;
}

// @ 0x10283dc0 exact
void sub_10283dc0()
{
    InterProceduralSolver::GlobalCallGraphPass.value = 0;
}
