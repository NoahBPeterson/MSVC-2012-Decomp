// build: ltcg
// Variables of p2dpc.obj, and the start-up functions that set them. Those that need no other are in initializers.cpp.
#include "startup.h"
#include "our_at_exit.h"

namespace Concurrency {
class __declspec(dllimport) reader_writer_lock {
public:
    reader_writer_lock();
    ~reader_writer_lock();
private:
    char field_0[0x28];         // the constructor in msvcr110.dll sets this much
};
}

extern TupleType g_103fa558;

// Held for writing when a compilation has to run alone (compile_shader.cpp).
// @ 0x10296ab0 exact
// @ 0x10297880 exact
Concurrency::reader_writer_lock g_103fa564;

// @ 0x10296ad0 exact
TupleType g_103fa594(g_103fa558);

// @ 0x10296ae0 exact
AccessControlled<int, ValidateNoWorkerWrite> DumpAmpShaderInfo;

// @ 0x10296af0 exact
TupleType g_103fa598(g_103fa594);

// @ 0x10296b00 exact
TupleType g_103fa55c(g_103fa558);

// The program registers more functions than these. A call with another has to be here, or the link puts the only address
// into OurAtExit itself.
void P2dpcRegister(ExitFunction fn)
{
    OurAtExit(fn);
}
