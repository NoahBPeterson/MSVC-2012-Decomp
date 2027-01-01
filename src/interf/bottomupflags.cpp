// Bottom-up interface information of the register allocator: the guarded BottomUpInformation
// flag getters (no-global-state refs/mods, no-unknown refs/kills, infinite loop), and a test
// of a PAS index against the interface's stored limit.
#include "bottomup.h"
#include "internal.h"
#include "context.h"


// @ 0x10050f30 exact
bool BottomUpInformation::get_ipSafeGlobalNotKilled()
{
    if (CanReadRealValue())
        return ipSafeGlobalNotKilled;
    return false;
}

// @ 0x10050ed0 exact
bool BottomUpInformation::get_ipSafeGlobalNotRefd()
{
    if (CanReadRealValue())
        return ipSafeGlobalNotRefd;
    return false;
}

// @ 0x1004f4d0 exact
void BottomUpInformation::set_ipSafeGlobalNotKilled(bool value)
{
    if (CanWriteRealValue())
        ipSafeGlobalNotKilled = value;
}

// @ 0x1004f500 exact
void BottomUpInformation::set_ipSafeGlobalNotRefd(bool value)
{
    if (CanWriteRealValue())
        ipSafeGlobalNotRefd = value;
}

// @ 0x1004f5a0 exact
void BottomUpInformation::set_ipNoGlobalStateRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateRefs = value;
}

// @ 0x1004f5c0 exact
void BottomUpInformation::set_ipNoUnknownKills(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownKills = value;
}

// @ 0x1004f5e0 exact
void BottomUpInformation::set_ipNoUnknownRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownRefs = value;
}

// @ 0x100f1c40 exact
void BottomUpInformation::set_ipHasOnlyCanCseIntrinsics(bool value)
{
    if (CanWriteRealValue())
        ipHasOnlyCanCseIntrinsics = value;
}

// @ 0x10050e20 exact
bool BottomUpInformation::get_ipNoGlobalStateMods()
{
    if (CanReadRealValue())
        return ipNoGlobalStateMods;
    return 0;
}

// @ 0x10050e40 exact
bool BottomUpInformation::get_ipNoGlobalStateRefs()
{
    if (CanReadRealValue())
        return ipNoGlobalStateRefs;
    return 0;
}

// @ 0x10050ef0 exact
bool BottomUpInformation::get_hasInfiniteLoop()
{
    if (CanReadRealValue())
        return hasInfiniteLoop;
    return 0;
}

// @ 0x10051000 exact
bool BottomUpInformation::get_ipNoUnknownRefs()
{
    if (CanReadRealValue())
        return ipNoUnknownRefs;
    return 0;
}

// @ 0x10051020 exact
bool BottomUpInformation::get_ipNoUnknownKills()
{
    if (CanReadRealValue())
        return ipNoUnknownKills;
    return 0;
}

// @ 0x10139cd0 exact
int __fastcall ItfIsTooBigPasIndex(unsigned index)
{
    return tlsContext.lastAddressPas >= index;
}
