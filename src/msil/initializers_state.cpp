// One-word global initialisers from msil.obj: the state of the module being read, then the operand types its tuples
// are made with. The functions have no public names and carry their addresses; so do all globals but NewMainSsr.
#include "startup.h"

struct tagSYMBOL;

struct RVAMapStruct;
struct RVAMapElem;

// bits: the base type in 12..16, the size in bytes below it.

// @ 0x10295d20 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa164;

// @ 0x10295d30 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103fa160;

// @ 0x10295d40 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> NewMainSsr;

// @ 0x10295d50 exact
AccessControlled<RVAMapStruct *, ValidateNoWorkerWrite> g_103fa16c;

// @ 0x10295d60 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103fa170;

// @ 0x10295d70 exact
AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa178;

// @ 0x10295d80 exact
AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;

// @ 0x10295d90 exact
TupleType g_103fa194(TY_FLOAT, 4);

// @ 0x10295da0 exact
TupleType g_103fa198(TY_FLOAT, 8);

// @ 0x10295db0 exact
TupleType g_103fa18c(TY_SIGNED, 2);

// @ 0x10295dc0 exact
TupleType g_103fa184(TY_SIGNED, 4);

// @ 0x10295dd0 exact
TupleType g_103fa190(TY_SIGNED, 8);

// @ 0x10295de0 exact
TupleType g_103fa188(TY_SIGNED, 1);

// @ 0x10295df0 exact
TupleType g_103fa1ac(TY_POINTER, 8);
