// build: ltcg /Ob0
// Keep the scalar deleting destructors out of line. LTCG sees that their
// delete flags are constant and reserves the argument slot without storing 1.
#include "utccom.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);

// @ 0x100f2080 forced 0,1,4,2,3
unsigned long CC2::ExternalRelease()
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

// @ 0x101946b0 forced 0,1,4,2,3
unsigned long CEnumExternalFilenames::ExternalRelease()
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

// @ 0x101b1f30 exact
unsigned long CLinkData::ExternalRelease()
{
    if (references) {
        InterlockedDecrement(&references);
        long n = references;
        if (n)
            return n;
        delete this;
    }
    return 0;
}
