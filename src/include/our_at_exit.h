// _OurAtExit (dll.obj): c2.dll's own atexit. The constructors of global objects register the destructors with it.
#pragma once
#include "access.h"
typedef void (__cdecl *ExitFunction)();
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7084;                              // how many
extern AccessControlled<ExitFunction, ValidateNoWorkerAccess> g_103e7088[128];
void assert(const unsigned short *file, int line);

// With its body, so that the link of the caller's file passes the argument in a register, as the original's did.
extern "C" __declspec(noinline) inline int __cdecl OurAtExit(ExitFunction fn)
{
    if (g_103e7084.value < 128) {
        int index = g_103e7084.value;
        ++g_103e7084.value;
        g_103e7088[index].value = fn;
        return 0;
    }
    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dll.cpp", 242);
    __assume(0);
}
