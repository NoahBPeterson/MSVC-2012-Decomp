#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "utccom.h"
#pragma intrinsic(memset)

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);

template<class T> static __forceinline void releaseContents(T *) {}
static __forceinline void releaseContents(CLinkData *owner)
{
    if (owner->ownsData && owner->data)
        free(owner->data);
}

template<class T>
static __forceinline unsigned long releaseOwner(T *owner, tagRECYCLEDATA &cache)
{
    unsigned long remaining = 0;
    if (owner->references) {
        InterlockedDecrement(&owner->references);
        long count = owner->references;
        if (!count) {
            releaseContents(owner);
            if (cache.count < 5) {
                memset(owner, 0, sizeof(T));
                cache.objects[cache.count] = owner;
                // Increment in memory after indexing, as in com_interfaces.cpp.
                ++(volatile int &)cache.count;
            } else {
                free(owner);
            }
        } else {
            remaining = count;
        }
    }
    return remaining;
}

// @ 0x10187500 forced 0,1,2,3,6,5/4; prio remaining first; reg remaining esi
unsigned long __stdcall CCOFFSym::XCOFFSymRO::Release()
{
    return releaseOwner(OWNER(CCOFFSym, symbolRO), RecycleData[RecycledCOFFSym]);
}

// @ 0x1018a5e0 forced 0,1,2,3,6,5/4; prio remaining first; reg remaining esi
unsigned long __stdcall CCOFFSym::XCOFFSymRW::Release()
{
    return releaseOwner(OWNER(CCOFFSym, symbolRW), RecycleData[RecycledCOFFSym]);
}

// @ 0x10190fd0 forced 0,1,2,3,6,5/4
unsigned long __stdcall CCOFFAuxSym::XCOFFAuxSym::Release()
{
    return releaseOwner(OWNER(CCOFFAuxSym, aux), RecycleData[RecycledCOFFAuxSym]);
}

// @ 0x1018a2c0 forced 0,1,2,3,6,4,5
unsigned long __stdcall CObjectContrib::XObjectContrib::Release()
{
    return releaseOwner(OWNER(CObjectContrib, contribution), RecycleData[RecycledObjectContrib]);
}

// @ 0x1018a320 forced 0,1,2,5,6,9,8,3,4,7; prio remaining first; reg remaining esi
unsigned long __stdcall CLinkData::XLinkDataRO::Release()
{
    return releaseOwner(OWNER(CLinkData, dataRO), RecycleData[RecycledLinkData]);
}
