#include <string.h>
#include "utccom.h"

extern "C" const _GUID IID_IUnknown;
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);

// Keep the returns in the member itself: an inlined helper reserves another
// register for its result. IUnknown falls back to the primary interface.
#define QUERY_INTERFACES(entries, primary)                                      \
    const _GUID *id;                                                           \
    for (unsigned i = 0; (id = entries[i].iid) != 0; ++i) {                   \
        if (!memcmp(iid, id, sizeof(_GUID))) {                                 \
            *out = (char *)this + entries[i].offset;                           \
            InterlockedIncrement(&references);                                 \
            return 1;                                                          \
        }                                                                      \
    }                                                                          \
    if (!memcmp(iid, &IID_IUnknown, sizeof(_GUID))) {                          \
        *out = &primary;                                                       \
        InterlockedIncrement(&references);                                     \
        return 1;                                                              \
    }                                                                          \
    *out = 0;                                                                  \
    return 0

// @ 0x100f8220 forced 0,1,2,3,4,5,6,10/7,8,9
int CC2::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CC2_interfaceEntries, publics);
}

// @ 0x100f74f0 forced 0,3,4,1,5,6,10,2/7,8,9
int CCOFF::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CCOFF_interfaceEntries, tableRO);
}

// @ 0x101200e0 forced 0,1,2,3,4,5,6,10/7,8,9
int CCOFFSym::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CCOFFSym_interfaceEntries, symbolRO);
}

// @ 0x1011e320 forced 0,3,4,1,5,6,10,2/7,8,9
int CCOFFAuxSym::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CCOFFAuxSym_interfaceEntries, aux);
}

// @ 0x100f5c70 forced 0,3,4,1,5,6,10,2/7,8,9
int CLinkData::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CLinkData_interfaceEntries, dataRO);
}

// @ 0x10194530 forced 0,3,4,1,5,6,10,2/7,8,9
int CLinkError::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CLinkError_interfaceEntries, error);
}

// @ 0x10119740 forced 0,3,4,1,5,6,10,2/7,8,9
int CObjectContrib::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CObjectContrib_interfaceEntries, contribution);
}

// @ 0x10118610 forced 0,3,4,1,5,6,10,2/7,8,9
int CPublicSym::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CPublicSym_interfaceEntries, publicSym);
}

// @ 0x101949d0 forced 0,3,4,1,5,6,10,2/7,8,9
int CEnumExternalFilenames::ExternalQueryInterface(const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CEnumExternalFilenames_interfaceEntries, names);
}
