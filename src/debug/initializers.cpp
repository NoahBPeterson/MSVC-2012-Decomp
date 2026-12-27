// build: ltcg
// Variables of debug.obj, and the start-up functions that set them.
#include <system_error>
#include <new>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "startup.h"
#include "our_at_exit.h"

// The library's error category for streams. `template std::_Iostream_error_category std::_Error_objects<int>::_Iostream_object;`
// makes the two functions, but c2 then puts the address of the table of virtual functions into the data (startup.h) and only
// the call is left. So the first is written out, with a barrier.
void __cdecl sub_102977f0();
// @ 0x102561f0 exact
void sub_102561f0()
{
    _ReadWriteBarrier();
    ::new (&std::_Error_objects<int>::_Iostream_object) std::_Iostream_error_category;
    OurAtExit(sub_102977f0);
}

// @ 0x102977f0 exact
void __cdecl sub_102977f0()
{
    typedef std::_Iostream_error_category Category;
    std::_Error_objects<int>::_Iostream_object.Category::~Category();
}

// @ 0x10256210 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> DbLogFilename;

// @ 0x10256220 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e707c;

// The program registers more functions than these. A call with another has to be here, or the link puts the only address
// into OurAtExit itself.
void DebugRegister(ExitFunction fn)
{
    OurAtExit(fn);
}
