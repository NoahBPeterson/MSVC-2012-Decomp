// Global initialisers from p2dpc.obj, and the exit function of its lock. The functions and the globals have no
// public names and carry their addresses.
#include "startup.h"

namespace Concurrency {
class reader_writer_lock {
public:
    __declspec(dllimport) __thiscall ~reader_writer_lock();
};
}

// bits: the base type in 12..16, the size in bytes below it.
extern Concurrency::reader_writer_lock g_103fa564;

// @ 0x10296b10 exact
TupleType g_103fa5a0(TY_POINTER, 8);

// @ 0x10296b20 exact
TupleType g_103fa558(TY_UNSIGNED, 4);

// @ 0x10296b30 exact
TupleType g_103fa59c(TY_UNSIGNED, 1);

// @ 0x10296b40 exact
TupleType g_103fa5a4(TY_VOID, 0);

// Runs at exit.
// @ 0x10297880 exact
void __cdecl sub_10297880()
{
    g_103fa564.~reader_writer_lock();
}
