// AddRef, Release and vtable-forwarding methods (utccom.obj).
#include "utccom.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *);
extern "C" long __stdcall InterlockedDecrement(long volatile *);

// @ 0x102241d0 exact
unsigned long __stdcall CC2::XCOFFObj::AddRef()
{
    long volatile *counter = &OWNER(CC2, object)->references;
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x102241f0 exact
unsigned long __stdcall CC2::XEnumPublics::AddRef()
{
    long volatile *counter = &OWNER(CC2, publics)->references;
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x10224210 exact
unsigned long __stdcall CCOFF::XCOFFSymTabRW::AddRef()
{
    long volatile *counter = &OWNER(CCOFF, tableRW)->references;
    InterlockedIncrement(counter);
    return *counter;
}
