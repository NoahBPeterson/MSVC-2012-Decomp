// Bottom-up interface information of the register allocator: the guarded BottomUpInformation
// flag getters (no-global-state refs/mods, no-unknown refs/kills, infinite loop), and a test
// of a PAS index against the interface's stored limit.
#include "internal.h"

class BottomUpInformation {
    unsigned char field_0[0x39];
    // One flag per bit of bytes 0x39..0x3b. The setters in src/interf/bottomup.cpp and
    // src/interf/bottomupinfo.cpp write bits 0x39.6, 0x39.7, 0x3a.2, 0x3a.4 and 0x3b.1.
    unsigned char ipNoUnknownKills : 1;             // 0x39 bit 0
    unsigned char ipNoUnknownRefs : 1;              // 0x39 bit 1
    unsigned char : 4;
    unsigned char ipPogoWillReturn : 1;             // 0x39 bit 6
    unsigned char ipNoGlobalStateMods : 1;          // 0x39 bit 7
    unsigned char ipNoGlobalStateRefs : 1;          // 0x3a bit 0
    unsigned char : 1;
    unsigned char ipIsDeadStoreable : 1;            // 0x3a bit 2
    unsigned char : 1;
    unsigned char ipIsNoThrow : 1;                  // 0x3a bit 4
    unsigned char : 3;
    unsigned char : 1;
    unsigned char hasInfiniteLoop : 1;              // 0x3b bit 1
    unsigned char : 6;
    bool CanReadRealValue();                       // private: mangling is AAE, not QAE
public:
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    bool get_hasInfiniteLoop();
    bool get_ipNoUnknownRefs();
    bool get_ipNoUnknownKills();
};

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

// The interface's PAS index limit, in the thread's block; only its offset is known.
extern __declspec(thread) unsigned tls_ec4c;

// @ 0x10139cd0 exact
int __fastcall ItfIsTooBigPasIndex(unsigned index)
{
    return tls_ec4c >= index;
}
