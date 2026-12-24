// Global initialisers from p2dpc.obj, and the exit function of its lock. The functions and the globals have no
// public names and carry their addresses.
#include "../include/tuple.h"

namespace Concurrency {
class reader_writer_lock {
public:
    __declspec(dllimport) __thiscall ~reader_writer_lock();
};
}

// bits: the base type in 12..16, the size in bytes below it.
extern TupleType g_103fa558, g_103fa59c, g_103fa5a0, g_103fa5a4;
extern Concurrency::reader_writer_lock g_103fa564;

// @ 0x10296b10 exact
void sub_10296b10()
{
    g_103fa5a0.bits = 0x3008;
}

// @ 0x10296b20 exact
void sub_10296b20()
{
    g_103fa558.bits = 0x2004;
}

// @ 0x10296b30 exact
void sub_10296b30()
{
    g_103fa59c.bits = 0x2001;
}

// @ 0x10296b40 exact
void sub_10296b40()
{
    g_103fa5a4.bits = 0x8000;
}

// Runs at exit.
// @ 0x10297880 exact
void sub_10297880()
{
    g_103fa564.~reader_writer_lock();
}
