// CLinkError and related accessors (utccom.obj).
#include "utccom.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);

// @ 0x102244a0 exact
unsigned long CLinkError::ExternalRelease()
{
    if (references) {
        InterlockedDecrement(&references);
        long n = references;
        if (!n) {
            delete this;
            return 0;
        }
        return n;
    }
    return 0;
}
