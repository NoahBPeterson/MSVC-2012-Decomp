// One-word global initialisers from msil.obj: the state of the module being read, then the operand types its tuples
// are made with. The functions have no public names and carry their addresses; so do all globals but NewMainSsr.
#include "../include/tuple.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;                                 // volatile: the original stores 0 with mov, not with and
};
struct RVAMapStruct;
struct RVAMapElem;

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103fa160;    // the token of the entry point
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa164;      // and its symbol
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> NewMainSsr;
extern AccessControlled<RVAMapStruct *, ValidateNoWorkerWrite> g_103fa16c;   // one entry for each section
extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa170;              // the number of entries
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;     // the tokens with an RVA, by RVA
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa178;     // the last of them

// bits: the base type in 12..16, the size in bytes below it.
extern TupleType g_103fa184, g_103fa188, g_103fa18c, g_103fa190;
extern TupleType g_103fa194, g_103fa198, g_103fa1ac;

// @ 0x10295d20 exact
void sub_10295d20()
{
    g_103fa164.value = 0;
}

// @ 0x10295d30 exact
void sub_10295d30()
{
    g_103fa160.value = 0;
}

// @ 0x10295d40 exact
void sub_10295d40()
{
    NewMainSsr.value = 0;
}

// @ 0x10295d50 exact
void sub_10295d50()
{
    g_103fa16c.value = 0;
}

// @ 0x10295d60 exact
void sub_10295d60()
{
    g_103fa170.value = 0;
}

// @ 0x10295d70 exact
void sub_10295d70()
{
    g_103fa178.value = 0;
}

// @ 0x10295d80 exact
void sub_10295d80()
{
    g_103fa174.value = 0;
}

// @ 0x10295d90 exact
void sub_10295d90()
{
    g_103fa194.bits = 0x5004;
}

// @ 0x10295da0 exact
void sub_10295da0()
{
    g_103fa198.bits = 0x5008;
}

// @ 0x10295db0 exact
void sub_10295db0()
{
    g_103fa18c.bits = 0x1002;
}

// @ 0x10295dc0 exact
void sub_10295dc0()
{
    g_103fa184.bits = 0x1004;
}

// @ 0x10295dd0 exact
void sub_10295dd0()
{
    g_103fa190.bits = 0x1008;
}

// @ 0x10295de0 exact
void sub_10295de0()
{
    g_103fa188.bits = 0x1001;
}

// @ 0x10295df0 exact
void sub_10295df0()
{
    g_103fa1ac.bits = 0x3008;
}
